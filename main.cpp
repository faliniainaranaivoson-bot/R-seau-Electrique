#include <cmath>     // std::abs
#include <iostream>  // std::cout
#include <memory>    // std::unique_ptr
#include <sstream>   // std::ostringstream
#include <stdexcept> // std::invalid_argument
#include <string>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Pilotable.hpp"
#include "noeuds/hpp/Thermique.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Duration;
using pg::Node;
using pg::Pilotable;
using pg::Power;
using pg::Producteur;
using pg::Scenario;
using pg::Thermique;

// =================================================================
//  OUTILS DE TEST
// =================================================================
// Compte les tests ratés. Une variable globale est tolérée dans ce fichier
// de test, mais pas dans le simulateur.
int echecs = 0;

// Affiche [OK] si la condition est vraie, [ECHEC] sinon, et compte les échecs
// pour le bilan final.
void verifier(bool condition, const char *nom)
{
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!condition)
        ++echecs;
}

// Compare une quantité à une valeur attendue avec une petite tolérance.
// On n'utilise pas ==, car 0.9 ne s'écrit pas exactement en binaire : un calcul
// qui devrait donner 59 peut donner 58.9999998.
// Le template permet d'utiliser la fonction avec Power, Energy et Duration.
template <class Tag>
bool proche(const pg::Quantity<Tag> &q, double attendu)
{
    return std::abs(q.getValue() - attendu) < 1e-4;
}

// Même principe que proche(), mais pour un double (coût, émissions).
bool procheDouble(double valeur, double attendu)
{
    return std::abs(valeur - attendu) < 1e-4;
}

// =================================================================
//  CLASSES DE TEST
// =================================================================
// Pilotable et Thermique sont encore abstraites, car p_disp n'est pas codée.
// Ces deux classes filles ajoutent un p_disp simplifié pour pouvoir créer des
// objets. Tout le reste du code testé est bien celui de Pilotable et Thermique.
class PilotableTest : public Pilotable
{
public:
    PilotableTest(const std::string &n, Power max, Power initial, Power rampe, double cout, double emission)
        : Pilotable(n, max, initial, rampe, cout, emission) {}
    Power p_disp(int, Scenario &) override { return pmax; }
};

// Renvoie true si le constructeur refuse ces valeurs avec une exception.
// Quand une exception est lancée dans le try, l'objet n'est pas créé et le
// programme passe directement au catch. Sans ce catch, il s'arrêterait net.
bool creationRefusee(double max, double rampe, double cout, double emission)
{
    try
    {
        PilotableTest p("F3", Power(max), Power(0.0), Power(rampe), cout, emission);
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

class ThermiqueTest : public Thermique
{
public:
    ThermiqueTest(const std::string &n, Power max, Power initial, Power rampe, double cout, double emission)
        : Thermique(n, max, initial, rampe, cout, emission) {}
    Power p_disp(int, Scenario &) override { return pmax; }
};

// =================================================================
//  TEST DE PILOTABLE
// =================================================================
void testPilotable()
{
    const Duration dt(1.0);

    // =================================================================
    //  ÉTAPE 1 : CRÉER UN PRODUCTEUR PILOTABLE
    // =================================================================
    // On reprend G1 dans Réseau.txt : 60 MW maximum, une puissance initiale de 0,
    // une rampe de 20 MW par pas, un coût de 90 et 0.4 de CO2 par MWh.
    std::cout << "\n--- Etape 1 : creation ---\n";
    PilotableTest g("G1", Power(60.0), Power(0.0), Power(20.0), 90.0, 0.4);
    verifier(g.getNom() == "G1", "le nom est G1");
    verifier(proche(g.p_inj_actuelle(), 0.0), "puissance injectee nulle au depart");
    verifier(procheDouble(g.getCout(), 90.0), "le cout est 90");
    verifier(procheDouble(g.getEmis(), 0.4), "le facteur d'emission est 0.4");
    verifier(g.pilotable(), "il est pilotable");

    // =================================================================
    //  ÉTAPE 2 : MONTER EN PUISSANCE
    // =================================================================
    // La rampe limite la variation d'un pas à l'autre. La puissance doit rester
    // entre p_precedente - rampe et p_precedente + rampe, et entre 0 et pmax.
    // setConsigne choisit la puissance, avancer() valide le pas en la copiant
    // dans p_precedente.
    std::cout << "\n--- Etape 2 : rampe montante ---\n";

    // On demande 60 en partant de 0 : la rampe limite à 0 + 20 = 20.
    g.setConsigne(Power(60.0));
    verifier(proche(g.p_inj_actuelle(), 20.0), "pas 1 : demande 60 -> 20 MW");

    // Sans avancer(), on est toujours dans le même pas : rappeler setConsigne ne
    // doit pas permettre de gagner 20 MW de plus.
    g.setConsigne(Power(60.0));
    verifier(proche(g.p_inj_actuelle(), 20.0), "deux consignes dans le meme pas -> toujours 20 MW");

    g.avancer();
    g.setConsigne(Power(60.0));
    verifier(proche(g.p_inj_actuelle(), 40.0), "pas 2 : demande 60 -> 40 MW");
    g.avancer();
    g.setConsigne(Power(60.0));
    verifier(proche(g.p_inj_actuelle(), 60.0), "pas 3 : demande 60 -> 60 MW");

    // La rampe autoriserait 60 + 20 = 80, mais pmax limite à 60.
    g.avancer();
    g.setConsigne(Power(100.0));
    verifier(proche(g.p_inj_actuelle(), 60.0), "demande 100 -> limitee a pmax = 60 MW");

    // =================================================================
    //  ÉTAPE 3 : BAISSER EN PUISSANCE
    // =================================================================
    // La rampe s'applique aussi à la baisse : une centrale ne s'arrête pas d'un
    // coup. On part de 60 MW.
    std::cout << "\n--- Etape 3 : rampe descendante ---\n";
    g.avancer();
    g.setConsigne(Power(0.0));
    verifier(proche(g.p_inj_actuelle(), 40.0), "demande 0 depuis 60 -> 40 MW");

    // Une baisse de 5 MW respecte la rampe : la consigne est prise telle quelle.
    g.avancer();
    g.setConsigne(Power(35.0));
    verifier(proche(g.p_inj_actuelle(), 35.0), "demande 35 depuis 40 -> 35 MW");

    // 35 - 20 = 15, puis 15 - 20 = -5 : la puissance doit s'arrêter à 0.
    g.avancer();
    g.setConsigne(Power(0.0));
    verifier(proche(g.p_inj_actuelle(), 15.0), "demande 0 depuis 35 -> 15 MW");
    g.avancer();
    g.setConsigne(Power(0.0));
    std::cout << '\n';
    verifier(proche(g.p_inj_actuelle(), 0.0), "demande 0 depuis 15 -> 0 MW, pas moins");

    // =================================================================
    //  ÉTAPE 4 : COÛT ET ÉMISSIONS
    // =================================================================
    // Le coût et le CO2 dépendent de l'énergie produite : puissance * durée.
    std::cout << "\n--- Etape 4 : cout et emissions ---\n";
    PilotableTest c("G2", Power(60.0), Power(0.0), Power(20.0), 90.0, 0.4);
    verifier(procheDouble(c.coutInstant(dt), 0.0), "a l'arret : cout nul");
    c.setConsigne(Power(20.0));
    std::cout << '\n';
    // 20 MW pendant 1 h = 20 MWh : 90 * 20 = 1800 et 0.4 * 20 = 8
    verifier(procheDouble(c.coutInstant(dt), 1800.0), "20 MW pendant 1 h : cout = 1800");
    verifier(procheDouble(c.emissionInstant(dt), 8.0), "20 MW pendant 1 h : emissions = 8");
    // En une demi-heure, on produit deux fois moins : le coût est divisé par 2.
    verifier(procheDouble(c.coutInstant(Duration(0.5)), 900.0), "20 MW pendant 0.5 h : cout = 900");

    // =================================================================
    //  ÉTAPE 5 : REVENIR AU DÉBUT
    // =================================================================
    // reset() doit remettre p_precedente à la puissance initiale, ici 30.
    // Le pas suivant peut donc monter jusqu'à 30 + 20 = 50.
    std::cout << "\n--- Etape 5 : reset ---\n";
    PilotableTest r("G3", Power(60.0), Power(30.0), Power(20.0), 90.0, 0.4);
    r.setConsigne(Power(10.0));
    r.avancer();
    r.reset();
    verifier(proche(r.p_inj_actuelle(), 0.0), "apres reset : plus d'injection");
    r.setConsigne(Power(60.0));
    verifier(proche(r.p_inj_actuelle(), 50.0), "apres reset : on repart de 30 -> 50 MW");

    // =================================================================
    //  ÉTAPE 6 : DONNÉES INVALIDES DANS LE CONSTRUCTEUR
    // =================================================================
    // Ces tests décrivent le comportement voulu. Un [ECHEC] signale une faille à
    // corriger dans Pilotable, pas une erreur du test.
    std::cout << "\n--- Etape 6 : constructeur ---\n";

    // pmax et la rampe sont des Power : c'est Quantity qui lance l'exception.
    verifier(creationRefusee(-60.0, 20.0, 90.0, 0.4), "pmax negative refusee");
    verifier(creationRefusee(60.0, -20.0, 90.0, 0.4), "rampe negative refusee");

    // Le coût et l'émission sont des double : Quantity ne les protège pas, c'est
    // donc le constructeur qui lance une exception. On teste chaque valeur à part
    // pour vérifier que les deux sont bien contrôlées.
    verifier(creationRefusee(60.0, 20.0, -90.0, 0.4), "cout negatif refuse");
    verifier(creationRefusee(60.0, 20.0, 90.0, -0.4), "emission negative refusee");
    // Zéro est une valeur valide : la création doit fonctionner.
    verifier(!creationRefusee(60.0, 20.0, 0.0, 0.0), "cout et emission nuls acceptes");

    // Une puissance initiale de 100 est impossible avec pmax = 60. Si elle est
    // acceptée, la borne basse vaut 100 - 20 = 80 et on injecte plus que pmax.
    PilotableTest tropHaut("F4", Power(60.0), Power(100.0), Power(20.0), 90.0, 0.4);
    tropHaut.reset();
    tropHaut.setConsigne(Power(0.0));
    std::cout << "injection obtenue : " << tropHaut.p_inj_actuelle() << " MW\n";
    verifier(tropHaut.p_inj_actuelle() <= Power(60.0), "puissance initiale > pmax : injection <= pmax");

    // La puissance initiale doit compter dès la création, sans appeler reset() :
    // en partant de 30, on doit pouvoir monter à 50.
    PilotableTest initial("F5", Power(60.0), Power(30.0), Power(20.0), 90.0, 0.4);
    initial.setConsigne(Power(60.0));
    std::cout << "injection obtenue : " << initial.p_inj_actuelle() << " MW\n";
    verifier(proche(initial.p_inj_actuelle(), 50.0), "puissance initiale prise en compte sans reset");

    // =================================================================
    //  ÉTAPE 7 : PAS DE FAUX MESSAGE D'ERREUR
    // =================================================================
    // Démarrer une centrale est normal et ne doit afficher aucune erreur.
    // On redirige std::cerr vers un texte pour voir ce qui y est écrit, puis on
    // le remet en place.
    std::cout << "\n--- Etape 7 : messages d'erreur ---\n";
    PilotableTest demarrage("F6", Power(60.0), Power(0.0), Power(20.0), 90.0, 0.4);
    std::ostringstream messages;
    std::streambuf *ancien = std::cerr.rdbuf(messages.rdbuf());
    demarrage.setConsigne(Power(10.0));
    std::cerr.rdbuf(ancien);
    verifier(messages.str().empty(), "demarrage normal : aucun message d'erreur");
}

// =================================================================
//  TEST DE THERMIQUE
// =================================================================
// Thermique n'ajoute que son constructeur : la rampe et les coûts viennent de
// Pilotable et sont déjà testés. On vérifie surtout que chaque paramètre est
// transmis au bon endroit.
void testThermique()
{
    // C1, la centrale à charbon de Réseau.txt. Toutes ses valeurs sont
    // différentes : deux paramètres inversés feraient échouer un test.
    std::cout << "\n--- Etape 1 : transmission des parametres ---\n";
    ThermiqueTest c("C1", Power(30.0), Power(10.0), Power(5.0), 40.0, 0.95);
    verifier(c.getNom() == "C1", "le nom est C1");
    verifier(procheDouble(c.getCout(), 40.0), "le cout est 40");
    verifier(procheDouble(c.getEmis(), 0.95), "le facteur d'emission est 0.95");
    verifier(c.pilotable(), "elle est pilotable");

    // On part de 10 avec une rampe de 5 : 15, puis 20, 25, 30, et pmax bloque.
    c.reset();
    c.setConsigne(Power(100.0));
    verifier(proche(c.p_inj_actuelle(), 15.0), "initiale 10 + rampe 5 -> 15 MW");
    for (int pas = 0; pas < 5; ++pas)
    {
        c.avancer();
        c.setConsigne(Power(100.0));
    }
    verifier(proche(c.p_inj_actuelle(), 30.0), "apres 5 autres pas -> limitee a pmax = 30 MW");

    // Le réseau verra la centrale comme un Producteur ou un Node.
    // unique_ptr la détruit à la fin de la fonction grâce à ~Node() virtual.
    std::cout << "\n--- Etape 2 : polymorphisme ---\n";
    Producteur &p = c;
    verifier(p.pilotable(), "pilotable vue comme un Producteur");
    std::unique_ptr<Node> noeud = std::make_unique<ThermiqueTest>("C2", Power(30.0), Power(0.0), Power(5.0), 40.0, 0.95);
    verifier(noeud->getNom() == "C2", "acces au nom via un Node");
}

int main()
{
    std::cout << "\n===== PILOTABLE =====\n";
    testPilotable();

    std::cout << "\n===== THERMIQUE =====\n";
    testThermique();

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
