#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Pilotable.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/outils.hpp"

using pg::Duration;
using pg::Pilotable;
using pg::Power;
using pg::Scenario;

// =================================================================
//  CLASSE DE TEST
// =================================================================
// Pilotable est encore abstraite, car p_disp n'est pas codée. Cette classe fille
// ajoute un p_disp simplifié pour pouvoir créer des objets. Tout le reste du
// code testé est bien celui de Pilotable.
class PilotableTest : public Pilotable
{
public:
    PilotableTest(const std::string &n, Power max, Power initial, Power rampe, double cout, double emission)
        : Pilotable(n, max, initial, rampe, cout, emission) {}
    Power p_disp(int, const Scenario &) const override { return pmax; }
};

// Renvoie true si le constructeur refuse ces valeurs avec une exception.
// Quand une exception est lancée dans le try, l'objet n'est pas créé et le
// programme passe directement au catch. Sans ce catch, il s'arrêterait net.
static bool creationRefusee(double max, double rampe, double cout, double emission, double initiale = 0.0)
{
    try
    {
        PilotableTest p("F3", Power(max), Power(initiale), Power(rampe), cout, emission);
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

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

    // Une puissance initiale de 100 est impossible avec pmax = 60 : exception.
    // Une puissance initiale égale à pmax est valide.
    verifier(creationRefusee(60.0, 20.0, 90.0, 0.4, 100.0), "puissance initiale > pmax refusee");
    verifier(!creationRefusee(60.0, 20.0, 90.0, 0.4, 60.0), "puissance initiale = pmax acceptee");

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

    // =================================================================
    //  ÉTAPE 8 : PUISSANCE DISPONIBLE
    // =================================================================
    // C'est le maximum atteignable à ce pas : min(pmax, p_precedente + rampe).
    // PilotableTest redéfinit p_disp : on écrit Pilotable::p_disp pour tester la
    // vraie version.
    std::cout << "\n--- Etape 8 : puissance disponible ---\n";
    const Scenario sc;
    PilotableTest d("F7", Power(60.0), Power(0.0), Power(25.0), 90.0, 0.4);
    verifier(proche(d.Pilotable::p_disp(0, sc), 25.0), "a l'arret : 0 + 25 = 25 MW");

    // Tant que le pas n'est pas validé par avancer(), le disponible ne bouge pas.
    d.setConsigne(Power(25.0));
    verifier(proche(d.Pilotable::p_disp(0, sc), 25.0), "consigne sans avancer : toujours 25 MW");
    d.avancer();
    verifier(proche(d.Pilotable::p_disp(1, sc), 50.0), "pas suivant : 25 + 25 = 50 MW");

    // Demander plus que le disponible doit donner exactement le disponible.
    d.setConsigne(Power(1000.0));
    verifier(proche(d.p_inj_actuelle(), 50.0), "consigne de 1000 -> injecte le disponible, 50 MW");
    d.avancer();
    verifier(proche(d.Pilotable::p_disp(2, sc), 60.0), "50 + 25 = 75 -> limitee a pmax = 60 MW");

    d.reset();
    verifier(proche(d.Pilotable::p_disp(0, sc), 25.0), "apres reset : de nouveau 25 MW");
}
