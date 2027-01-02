// Tests des classes déjà terminées : Quantity, Batterie, Producteur,
// Pilotable, Thermique, NonPilotable, Solaire et Eolien.
// Ce fichier est un programme à part, avec son propre main. Il ne faut donc pas
// le compiler avec main.cpp, qui contient le test de la classe en cours.
//
// Pour le lancer, depuis la racine du projet :
//   g++ -std=c++17 -I. tests.cpp noeuds/cpp/Node.cpp noeuds/cpp/Batterie.cpp noeuds/cpp/Producteur.cpp noeuds/cpp/Pilotable.cpp noeuds/cpp/Thermique.cpp noeuds/cpp/NonPilotable.cpp noeuds/cpp/Solaire.cpp noeuds/cpp/Eolien.cpp -o tests.exe
//   .\tests.exe

#include <cmath>    // std::abs
#include <iostream> // std::cout
#include <memory>   // std::unique_ptr
#include <sstream>  // std::ostringstream
#include <stdexcept> // std::invalid_argument
#include <string>
#include <type_traits> // std::is_abstract
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Batterie.hpp"
#include "noeuds/hpp/Eolien.hpp"
#include "noeuds/hpp/NonPilotable.hpp"
#include "noeuds/hpp/Pilotable.hpp"
#include "noeuds/hpp/Producteur.hpp"
#include "noeuds/hpp/Solaire.hpp"
#include "noeuds/hpp/Thermique.hpp"
#include "simulation/hpp/Scenario.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Batterie;
using pg::Duration;
using pg::Energy;
using pg::Eolien;
using pg::Node;
using pg::NonPilotable;
using pg::Pilotable;
using pg::Power;
using pg::Producteur;
using pg::Scenario;
using pg::Solaire;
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

// Renvoie true si Power refuse cette valeur avec une exception.
// Sans le catch, l'exception arrêterait tout le programme.
bool puissanceRefusee(double valeur)
{
    try
    {
        Power p(valeur);
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

// Même principe pour 10 MW multipliés ou divisés par un facteur négatif.
bool facteurNegatifRefuse(bool division)
{
    Power p(10.0);
    try
    {
        if (division)
            p /= -2.0;
        else
            p *= -2.0;
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

// Même principe pour une batterie de 100 MWh, selon son stock initial.
bool batterieRefusee(double stockInitial)
{
    try
    {
        Batterie b("F1", Power(25.0), Energy(100.0), Energy(stockInitial));
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

// =================================================================
//  TEST DE QUANTITY
// =================================================================
void testQuantity()
{
    const Power zero;
    const Power a(30.0);
    const Power b(20.0);

    verifier(zero == Power(0.0), "constructeur par defaut");

    verifier(a + b == Power(50.0), "a + b");
    verifier(a - b == Power(10.0), "a - b");
    verifier(a * 2.0 == Power(60.0), "a * 2");
    verifier(a / 2.0 == Power(15.0), "a / 2");
    verifier(a == Power(30.0), "a non modifie");

    Power c(10.0);
    c += a;
    verifier(c == Power(40.0), "+=");
    c -= b;
    verifier(c == Power(20.0), "-=");
    c *= 3.0;
    verifier(c == Power(60.0), "*=");
    c /= 4.0;
    verifier(c == Power(15.0), "/=");

    verifier(a != b, "!=");
    verifier(b < a, "<");
    verifier(a > b, ">");
    verifier(a <= a, "<=");
    verifier(a >= b, ">=");

    const Duration dt(2.0);
    const Energy e = a * dt;
    verifier(e == Energy(60.0), "Power * Duration = Energy");

    std::cout << "Affichage : " << a << " MW, " << e << " MWh\n";

    // Un facteur négatif donnerait une quantité négative : il est refusé.
    verifier(facteurNegatifRefuse(false), "*= -2 refuse");
    verifier(facteurNegatifRefuse(true), "/= -2 refuse");

    // La division par 0 donne 0 avec un message, pour / comme pour /=.
    Power d(10.0);
    d /= 0.0;
    verifier(d == Power(0.0), "10 /= 0 vaut 0");
    verifier(Power(10.0) / 0.0 == Power(0.0), "10 / 0 vaut 0");

    // Chaque ligne doit REFUSER de compiler : decommente-les une par une.
    // Power p = 50.0;
    // auto x = a + e;
    // bool y = (a < e);
    // auto z = a * b;
}

// =================================================================
//  TEST DE BATTERIE
// =================================================================
void testBatterie()
{
    // Chaque pas de simulation dure 1 heure.
    // Rappel : énergie (MWh) = puissance (MW) * durée (h).
    const Duration dt(1.0);

    // =================================================================
    //  ÉTAPE 1 : CRÉER UNE BATTERIE
    // =================================================================
    // On reprend les valeurs de B1 dans Réseau.txt : une puissance max de 25 MW,
    // une capacité de 100 MWh et un stock de départ de 50 MWh.
    // Le rendement de 0.9 est fixé dans la classe.
    std::cout << "\n--- Etape 1 : creation ---\n";
    Batterie b("B1", Power(25.0), Energy(100.0), Energy(50.0));

    // getNom() est définie dans Node : ce test vérifie donc aussi l'héritage.
    verifier(b.getNom() == "B1", "le nom est B1");
    verifier(proche(b.Etat(), 50.0), "le stock initial est 50 MWh");
    // On n'a encore rien demandé à la batterie : ses deux puissances sont nulles.
    verifier(proche(b.getPch(), 0.0), "puissance de charge nulle au depart");
    verifier(proche(b.getPdis(), 0.0), "puissance de decharge nulle au depart");

    // =================================================================
    //  ÉTAPE 2 : CHARGER LA BATTERIE
    // =================================================================
    // La charge se fait en deux temps : setCharge fixe la puissance p_ch, puis
    // avancerPas fait passer le temps et met le stock à jour.
    //
    // p_ch est la plus petite de ces trois limites :
    //   - la demande : on ne prend pas plus que ce qui est proposé
    //   - pmax : la batterie ne supporte pas une puissance plus élevée
    //   - (emax - stock) / (n * dt) : la puissance qui la remplit juste à fond
    std::cout << "\n--- Etape 2 : charge ---\n";

    // Ici, c'est la demande qui limite : min(10, 25, 50/0.9 = 55.6) = 10
    b.setCharge(Power(10.0), dt);
    verifier(proche(b.getPch(), 10.0), "demande 10 -> charge a 10 MW");
    // Le stock n'a pas bougé, car avancerPas n'a pas encore été appelé.
    verifier(proche(b.Etat(), 50.0), "setCharge seul ne change pas le stock");

    // Le rendement fait perdre 10 % de l'énergie reçue, donc sur 10 MWh
    // seuls 9 sont stockés : 50 + 0.9 * 10 * 1 = 59
    b.avancerPas(dt);
    verifier(proche(b.Etat(), 59.0), "apres 1 h : 50 + 0.9 * 10 = 59 MWh");

    // Cette fois, c'est pmax qui limite : min(40, 25, 41/0.9 = 45.6) = 25
    b.setCharge(Power(40.0), dt);
    verifier(proche(b.getPch(), 25.0), "demande 40 -> limitee a pmax = 25 MW");

    // Il ne reste que 9 MWh de place : c'est elle qui limite.
    // Avec les pertes, il faut 9 / 0.9 = 10 MW pour la remplir : min(40, 25, 10) = 10
    Batterie presquePleine("B2", Power(25.0), Energy(100.0), Energy(91.0));
    presquePleine.setCharge(Power(40.0), dt);
    verifier(proche(presquePleine.getPch(), 10.0), "presque pleine -> limitee a 10 MW");
    // Le stock arrive donc exactement à la capacité : 91 + 0.9 * 10 = 100
    presquePleine.avancerPas(dt);
    verifier(proche(presquePleine.Etat(), 100.0), "elle se remplit a 100 MWh, pas plus");

    // =================================================================
    //  ÉTAPE 3 : DÉCHARGER LA BATTERIE
    // =================================================================
    // Le principe est le même, mais les pertes jouent dans l'autre sens : pour
    // fournir P au réseau, la batterie doit puiser P / n dans son stock.
    //
    // p_dis est la plus petite de ces trois limites :
    //   - la demande : on ne fournit pas plus que ce qui est demandé
    //   - pmax : la même limite de puissance que pour la charge
    //   - n * stock / dt : la puissance qui la vide complètement
    std::cout << "\n--- Etape 3 : decharge ---\n";
    Batterie d("B3", Power(25.0), Energy(100.0), Energy(50.0));

    // La demande limite : min(9, 25, 0.9*50 = 45) = 9
    d.setDecharge(Power(9.0), dt);
    verifier(proche(d.getPdis(), 9.0), "demande 9 -> decharge a 9 MW");

    // Pour fournir 9 MWh, la batterie en puise 9 / 0.9 = 10 : 50 - 10 = 40
    d.avancerPas(dt);
    verifier(proche(d.Etat(), 40.0), "apres 1 h : 50 - 9 / 0.9 = 40 MWh");

    // pmax limite : min(40, 25, 0.9*40 = 36) = 25
    d.setDecharge(Power(40.0), dt);
    verifier(proche(d.getPdis(), 25.0), "demande 40 -> limitee a pmax = 25 MW");

    // Le stock limite : avec 10 MWh, on ne peut fournir que 0.9 * 10 = 9 MW,
    // donc min(40, 25, 9) = 9
    Batterie presqueVide("B4", Power(25.0), Energy(100.0), Energy(10.0));
    presqueVide.setDecharge(Power(40.0), dt);
    verifier(proche(presqueVide.getPdis(), 9.0), "presque vide -> limitee a 9 MW");
    // Le stock arrive donc exactement à zéro : 10 - 9 / 0.9 = 0
    presqueVide.avancerPas(dt);
    verifier(proche(presqueVide.Etat(), 0.0), "elle se vide a 0 MWh, pas moins");

    // =================================================================
    //  ÉTAPE 4 : JAMAIS CHARGE ET DÉCHARGE EN MÊME TEMPS
    // =================================================================
    // setCharge doit remettre p_dis à 0, et setDecharge doit remettre p_ch à 0.
    // La batterie d est encore en décharge à 25 MW depuis l'étape 3 : on la fait
    // changer de sens deux fois pour vérifier les deux cas.
    std::cout << "\n--- Etape 4 : charge et decharge exclusives ---\n";
    d.setCharge(Power(10.0), dt);
    verifier(proche(d.getPch(), 10.0) && proche(d.getPdis(), 0.0), "charger annule la decharge");
    d.setDecharge(Power(10.0), dt);
    verifier(proche(d.getPdis(), 10.0) && proche(d.getPch(), 0.0), "decharger annule la charge");

    // =================================================================
    //  ÉTAPE 5 : CHANGER LA DURÉE DU PAS
    // =================================================================
    // Avec dt = 1, un "* dt" oublié dans une formule ne se verrait pas, car
    // multiplier par 1 ne change rien. On teste donc avec une demi-heure :
    // 50 + 0.9 * 20 * 0.5 = 59
    std::cout << "\n--- Etape 5 : pas d'une demi-heure ---\n";
    const Duration demiHeure(0.5);
    Batterie h("B5", Power(25.0), Energy(100.0), Energy(50.0));
    h.setCharge(Power(20.0), demiHeure);
    h.avancerPas(demiHeure);
    verifier(proche(h.Etat(), 59.0), "20 MW pendant 0.5 h : stock = 59 MWh");

    // =================================================================
    //  ÉTAPE 6 : UTILISER UNE BATTERIE COMME UN NODE
    // =================================================================
    // Le réseau manipulera tous ses éléments par des Node*. On vérifie donc
    // qu'une Batterie reste utilisable à travers un pointeur vers Node.
    // unique_ptr la détruit automatiquement à la fin du bloc { }, et cette
    // destruction est correcte parce que ~Node() est virtual.
    // Ce test ne mesure pas les fuites mémoire.
    std::cout << "\n--- Etape 6 : batterie vue comme un Node ---\n";
    {
        std::unique_ptr<Node> noeud = std::make_unique<Batterie>("B6", Power(25.0), Energy(100.0), Energy(50.0));
        verifier(noeud->getNom() == "B6", "acces au nom via un Node");
    }

    // =================================================================
    //  ÉTAPE 7 : REFUSER LES VALEURS NÉGATIVES
    // =================================================================
    // Créer une quantité négative est une erreur : le constructeur de Quantity
    // lance une exception. Zéro reste une valeur valide.
    std::cout << "\n--- Etape 7 : valeurs negatives ---\n";
    verifier(puissanceRefusee(-5.0), "Power(-5) refusee");
    verifier(!puissanceRefusee(0.0), "Power(0) acceptee");

    // Une soustraction n'est pas une erreur de saisie : elle ne lance pas
    // d'exception, mais son résultat s'arrête à 0.
    const Power difference = Power(10.0) - Power(30.0);
    verifier(proche(difference, 0.0), "10 - 30 vaut 0");

    // operator-= suit la même règle (operator- l'utilise pour son calcul).
    Power p(10.0);
    p -= Power(30.0);
    // std::cout << p;
    verifier(proche(p, 0.0), "10 -= 30 vaut 0, comme 10 - 30");

    // =================================================================
    //  ÉTAPE 8 : CAS LIMITES DU STOCK
    // =================================================================
    // Quoi qu'il arrive, le stock doit rester inférieur ou égal à la capacité.
    std::cout << "\n--- Etape 8 : failles connues ---\n";

    // Un stock de départ supérieur à la capacité (100) est impossible : le
    // constructeur lance une exception. Un stock égal à la capacité est valide.
    verifier(batterieRefusee(150.0), "stock initial 150 refuse");
    verifier(batterieRefusee(-10.0), "stock initial negatif refuse");
    verifier(!batterieRefusee(100.0), "stock initial 100 = capacite accepte");

    // p_ch est calculée pour remplir la batterie en un seul pas. Si on avance une
    // deuxième fois sans rappeler setCharge, p_ch n'a pas changé : avancerPas doit
    // donc limiter le stock lui-même (90 -> 100 -> 100, et non 110).
    Batterie deuxPas("F2", Power(25.0), Energy(100.0), Energy(90.0));
    deuxPas.setCharge(Power(25.0), dt);
    deuxPas.avancerPas(dt);
    deuxPas.avancerPas(dt);
    std::cout << deuxPas.Etat().getValue() << "\n";
    verifier(deuxPas.Etat().getValue() <= 100.0 + 1e-4, "deux pas de suite : stock <= capacite");
}

// =================================================================
//  TEST DE PRODUCTEUR
// =================================================================
// Producteur est abstraite : p_disp et pilotable sont virtuelles pures (= 0),
// donc on ne peut pas créer de Producteur directement. On écrit ici une classe
// fille minimale, qui sert seulement à tester le code hérité de Producteur.
class ProducteurTest : public Producteur
{
private:
    bool estPilotable;

public:
    ProducteurTest(std::string n, Power p, bool pilotable) : Producteur(n, p), estPilotable(pilotable) {}

    // Version simplifiée : toute la puissance max est toujours disponible.
    // Les paramètres n'ont pas de nom, car ils ne sont pas utilisés.
    Power p_disp(int, const Scenario &) const override { return pmax; }
    bool pilotable() const override { return estPilotable; }
};

void testProducteur()
{
    // =================================================================
    //  ÉTAPE 1 : CRÉER UN PRODUCTEUR
    // =================================================================
    // On reprend S1 dans Réseau.txt : un producteur solaire de 50 MW maximum.
    // Un producteur solaire n'est pas pilotable : on ne commande pas le soleil.
    std::cout << "\n--- Etape 1 : creation ---\n";
    ProducteurTest s("S1", Power(50.0), false);

    // getNom() est définie dans Node : ce test vérifie donc aussi l'héritage.
    verifier(s.getNom() == "S1", "le nom est S1");
    // On n'a encore rien demandé : le producteur n'injecte rien sur le réseau.
    verifier(proche(s.p_inj_actuelle(), 0.0), "puissance injectee nulle au depart");

    // =================================================================
    //  ÉTAPE 2 : INJECTER UNE PUISSANCE AUTORISÉE
    // =================================================================
    // setInjection fixe la puissance envoyée au réseau. Tant qu'elle ne dépasse
    // pas pmax, elle doit être acceptée telle quelle.
    std::cout << "\n--- Etape 2 : injection normale ---\n";
    s.setInjection(Power(30.0));
    verifier(proche(s.p_inj_actuelle(), 30.0), "demande 30 -> injecte 30 MW");

    // La nouvelle valeur remplace l'ancienne, elle ne s'y ajoute pas :
    // on attend 10, et non 30 + 10 = 40.
    s.setInjection(Power(10.0));
    verifier(proche(s.p_inj_actuelle(), 10.0), "demande 10 ensuite -> injecte 10 MW, pas 40");

    // On doit aussi pouvoir arrêter complètement la production.
    s.setInjection(Power(0.0));
    verifier(proche(s.p_inj_actuelle(), 0.0), "demande 0 -> production arretee");

    // =================================================================
    //  ÉTAPE 3 : RESPECTER LA PUISSANCE MAX
    // =================================================================
    // On teste autour de la limite, car c'est là que se cachent souvent les
    // erreurs, par exemple un >= écrit à la place d'un >.
    std::cout << "\n--- Etape 3 : limite pmax (un message d'erreur attendu) ---\n";

    // Exactement pmax : c'est autorisé, donc sans message d'erreur.
    s.setInjection(Power(50.0));
    verifier(proche(s.p_inj_actuelle(), 50.0), "demande 50 = pmax -> acceptee");

    // Au-dessus de pmax : la puissance est ramenée à 50, avec un message.
    // On repasse d'abord à 0, sinon p_inj vaudrait déjà 50 et le test
    // réussirait même si setInjection ne faisait rien.
    s.setInjection(Power(0.0));
    s.setInjection(Power(80.0));
    std::cout << '\n';
    verifier(proche(s.p_inj_actuelle(), 50.0), "demande 80 -> limitee a pmax = 50 MW");

    // =================================================================
    //  ÉTAPE 4 : REFUSER UNE PUISSANCE NÉGATIVE
    // =================================================================
    // Power(-20) lance une exception avant même l'appel de setInjection : la
    // puissance injectée doit donc garder sa valeur précédente.
    std::cout << "\n--- Etape 4 : puissance negative ---\n";
    s.setInjection(Power(30.0));
    bool refusee = false;
    try
    {
        s.setInjection(Power(-20.0));
    }
    catch (const std::invalid_argument &)
    {
        refusee = true;
    }
    verifier(refusee, "demande -20 refusee");
    verifier(proche(s.p_inj_actuelle(), 30.0), "l'injection reste a 30 MW");

    // =================================================================
    //  ÉTAPE 5 : DEUX PRODUCTEURS INDÉPENDANTS
    // =================================================================
    // Chaque producteur a ses propres attributs : agir sur l'un ne doit rien
    // changer pour l'autre. G1 est la centrale à gaz de Réseau.txt (60 MW).
    std::cout << "\n--- Etape 5 : producteurs independants ---\n";
    ProducteurTest g("G1", Power(60.0), true);
    s.setInjection(Power(20.0));
    g.setInjection(Power(55.0));
    verifier(proche(s.p_inj_actuelle(), 20.0), "S1 injecte toujours 20 MW");
    verifier(proche(g.p_inj_actuelle(), 55.0), "G1 injecte 55 MW");

    // =================================================================
    //  ÉTAPE 6 : CLASSE ABSTRAITE ET POLYMORPHISME
    // =================================================================
    // is_abstract est vrai si la classe a au moins une méthode virtuelle pure :
    // il est alors impossible d'écrire Producteur p("P", Power(10.0));
    std::cout << "\n--- Etape 6 : polymorphisme ---\n";
    verifier(std::is_abstract<Producteur>::value, "Producteur est abstraite");

    // On manipule les deux objets par une référence vers Producteur. Comme
    // pilotable() est virtuelle, c'est bien la version de la classe fille qui
    // est appelée, et chacun donne sa propre réponse.
    Producteur &solaire = s;
    Producteur &gaz = g;
    verifier(!solaire.pilotable(), "S1 (solaire) n'est pas pilotable");
    verifier(gaz.pilotable(), "G1 (gaz) est pilotable");

    // Le réseau stockera ses éléments dans des Node*. unique_ptr détruit l'objet
    // à la fin du bloc { }, correctement parce que ~Node() est virtual.
    // Ce test ne mesure pas les fuites mémoire.
    {
        std::unique_ptr<Node> noeud = std::make_unique<ProducteurTest>("C1", Power(30.0), true);
        verifier(noeud->getNom() == "C1", "acces au nom via un Node");
    }

    // p_disp n'est pas testée ici : elle dépend de chaque classe fille.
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
    Power p_disp(int, const Scenario &) const override { return pmax; }
};

// Renvoie true si le constructeur refuse ces valeurs avec une exception.
// Quand une exception est lancée dans le try, l'objet n'est pas créé et le
// programme passe directement au catch. Sans ce catch, il s'arrêterait net.
bool creationRefusee(double max, double rampe, double cout, double emission, double initiale = 0.0)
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

class ThermiqueTest : public Thermique
{
public:
    ThermiqueTest(const std::string &n, Power max, Power initial, Power rampe, double cout, double emission)
        : Thermique(n, max, initial, rampe, cout, emission) {}
    Power p_disp(int, const Scenario &) const override { return pmax; }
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

// =================================================================
//  SCÉNARIO DE TEST
// =================================================================
// Scenario::n et Scenario::v sont déclarées mais pas encore codées. On en donne
// ici une version simplifiée, qui renvoie la météo choisie par le test.
// À SUPPRIMER quand elles seront codées dans Scenario.cpp, sinon l'édition de
// liens signalera une double définition.
float nuagesTest = 0.0f; // couverture nuageuse, entre 0 et 1
float ventTest = 0.0f;   // vitesse du vent en m/s

float Scenario::n(int) const { return nuagesTest; }
float Scenario::v(int) const { return ventTest; }

// =================================================================
//  CLASSE DE TEST
// =================================================================
// NonPilotable est abstraite. Cette classe fille renvoie une puissance que le
// test choisit, pour vérifier NonPilotable sans dépendre du soleil ou du vent.
class NonPilotableTest : public NonPilotable
{
public:
    Power dispo;

    NonPilotableTest(const std::string &n, Power max, Power d) : NonPilotable(n, max), dispo(d) {}
    Power p_disp(int, const Scenario &) const override { return dispo; }
};

// =================================================================
//  TEST DE NONPILOTABLE
// =================================================================
void testNonPilotable()
{
    const Scenario sc;

    std::cout << "\n--- Etape 1 : creation ---\n";
    verifier(std::is_abstract<NonPilotable>::value, "NonPilotable est abstraite");
    NonPilotableTest p("N1", Power(50.0), Power(30.0));
    verifier(p.getNom() == "N1", "le nom est N1");
    verifier(!p.pilotable(), "il n'est pas pilotable");
    verifier(proche(p.getPdisp(), 0.0), "puissance disponible nulle au depart");
    verifier(proche(p.p_inj_actuelle(), 0.0), "puissance injectee nulle au depart");
    verifier(proche(p.getPecr(), 0.0), "puissance ecretee nulle au depart");

    // Par défaut, toute la puissance disponible est injectée.
    std::cout << "\n--- Etape 2 : calculer la puissance disponible ---\n";
    p.calculerDisponible(0, sc);
    verifier(proche(p.getPdisp(), 30.0), "30 MW disponibles");
    verifier(proche(p.p_inj_actuelle(), 30.0), "tout est injecte : 30 MW");
    verifier(proche(p.getPecr(), 0.0), "rien n'est ecrete");

    // Écrêter, c'est injecter moins que le disponible. Le reste est perdu, et on
    // doit toujours avoir : injecté + écrêté = disponible.
    std::cout << "\n--- Etape 3 : ecretage ---\n";
    p.ecreter(Power(20.0));
    verifier(proche(p.p_inj_actuelle(), 20.0), "cible 20 -> injecte 20 MW");
    verifier(proche(p.getPecr(), 10.0), "cible 20 -> ecrete 10 MW");
    verifier(proche(p.getPdisp(), 30.0), "le disponible ne change pas");

    // Le calcul repart du disponible (30), pas de l'injection précédente (20).
    p.ecreter(Power(25.0));
    verifier(proche(p.p_inj_actuelle(), 25.0), "cible 25 ensuite -> injecte 25 MW");
    verifier(proche(p.getPecr(), 5.0), "cible 25 ensuite -> ecrete 5 MW");

    p.ecreter(Power(0.0));
    verifier(proche(p.p_inj_actuelle(), 0.0), "cible 0 -> rien n'est injecte");
    verifier(proche(p.getPecr(), 30.0), "cible 0 -> tout est ecrete");

    // On ne peut pas injecter plus que le disponible, même sous pmax (50).
    p.ecreter(Power(40.0));
    verifier(proche(p.p_inj_actuelle(), 30.0), "cible 40 -> limitee au disponible = 30 MW");
    verifier(proche(p.getPecr(), 0.0), "cible 40 -> rien n'est ecrete");

    // L'écrêtage d'un pas ne doit pas rester au pas suivant.
    std::cout << "\n--- Etape 4 : pas suivant ---\n";
    p.ecreter(Power(10.0));
    p.dispo = Power(45.0);
    p.calculerDisponible(1, sc);
    verifier(proche(p.getPdisp(), 45.0), "nouveau disponible : 45 MW");
    verifier(proche(p.p_inj_actuelle(), 45.0), "tout est de nouveau injecte");
    verifier(proche(p.getPecr(), 0.0), "l'ecretage est remis a 0");

    // On écrête d'abord, pour que les trois puissances soient non nulles.
    std::cout << "\n--- Etape 5 : reset ---\n";
    p.ecreter(Power(10.0));
    p.reset();
    verifier(proche(p.getPdisp(), 0.0), "disponible remis a 0");
    verifier(proche(p.p_inj_actuelle(), 0.0), "injection remise a 0");
    verifier(proche(p.getPecr(), 0.0), "ecretage remis a 0");
}

// =================================================================
//  TEST DE SOLAIRE
// =================================================================
// Formule : pmax * max(0, sin(pi * (h - 6) / 12)) * (1 - nuages)
void testSolaire()
{
    const Scenario sc;
    // S1 dans Réseau.txt : 50 MW maximum.
    Solaire s("S1", Power(50.0));

    std::cout << "\n--- Etape 1 : journee sans nuages ---\n";
    nuagesTest = 0.0f;
    verifier(s.getNom() == "S1", "le nom est S1");
    verifier(!s.pilotable(), "il n'est pas pilotable");
    // La nuit, le sinus est négatif : sans le max, Power lancerait une exception.
    verifier(proche(s.p_disp(0, sc), 0.0), "0 h : nuit, 0 MW");
    verifier(proche(s.p_disp(6, sc), 0.0), "6 h : lever du soleil, 0 MW");
    // sin(pi / 6) = 0.5
    verifier(proche(s.p_disp(8, sc), 25.0), "8 h : la moitie, 25 MW");
    verifier(proche(s.p_disp(12, sc), 50.0), "12 h : pmax, 50 MW");
    verifier(proche(s.p_disp(16, sc), 25.0), "16 h : la moitie, 25 MW");
    verifier(proche(s.p_disp(18, sc), 0.0), "18 h : coucher du soleil, 0 MW");
    verifier(proche(s.p_disp(23, sc), 0.0), "23 h : nuit, 0 MW");

    // t compte les heures depuis le début : 36 est midi, le deuxième jour.
    std::cout << "\n--- Etape 2 : plusieurs jours ---\n";
    verifier(proche(s.p_disp(36, sc), 50.0), "t = 36 : midi le lendemain, 50 MW");
    verifier(proche(s.p_disp(48, sc), 0.0), "t = 48 : minuit, 0 MW");

    std::cout << "\n--- Etape 3 : nuages ---\n";
    nuagesTest = 0.25f;
    verifier(proche(s.p_disp(12, sc), 37.5), "midi, 25 % de nuages : 37.5 MW");
    nuagesTest = 1.0f;
    verifier(proche(s.p_disp(12, sc), 0.0), "midi, ciel couvert : 0 MW");

    std::cout << "\n--- Etape 4 : avec le code de NonPilotable ---\n";
    nuagesTest = 0.0f;
    s.calculerDisponible(12, sc);
    s.ecreter(Power(35.0));
    verifier(proche(s.p_inj_actuelle(), 35.0), "ecrete a 35 : injecte 35 MW");
    verifier(proche(s.getPecr(), 15.0), "ecrete a 35 : perd 15 MW");
}

// =================================================================
//  TEST D'EOLIEN
// =================================================================
// Sous 3 m/s : rien. De 3 à 12 : pmax * ((v - 3) / 9)^3. De 12 à 25 : pmax.
// Au-dessus de 25 : l'éolienne s'arrête par sécurité.
void testEolien()
{
    const Scenario sc;
    // W1 dans Réseau.txt : 40 MW maximum.
    Eolien w("W1", Power(40.0));

    std::cout << "\n--- Etape 1 : vent trop faible ---\n";
    verifier(w.getNom() == "W1", "le nom est W1");
    verifier(!w.pilotable(), "il n'est pas pilotable");
    ventTest = 0.0f;
    verifier(proche(w.p_disp(0, sc), 0.0), "0 m/s : 0 MW");
    // Sans le premier if, le cube serait négatif et Power lancerait une exception.
    ventTest = 2.5f;
    verifier(proche(w.p_disp(0, sc), 0.0), "2.5 m/s : 0 MW");
    ventTest = 3.0f;
    verifier(proche(w.p_disp(0, sc), 0.0), "3 m/s : demarrage, 0 MW");

    // À mi-chemin entre 3 et 12, on a 0.5^3 = 0.125, et non la moitié de pmax.
    std::cout << "\n--- Etape 2 : montee en puissance ---\n";
    ventTest = 7.5f;
    verifier(proche(w.p_disp(0, sc), 5.0), "7.5 m/s : 40 * 0.125 = 5 MW");

    std::cout << "\n--- Etape 3 : pleine puissance ---\n";
    ventTest = 12.0f;
    verifier(proche(w.p_disp(0, sc), 40.0), "12 m/s : pmax, 40 MW");
    ventTest = 18.0f;
    verifier(proche(w.p_disp(0, sc), 40.0), "18 m/s : pmax, 40 MW");
    ventTest = 25.0f;
    verifier(proche(w.p_disp(0, sc), 40.0), "25 m/s : encore pmax, 40 MW");

    std::cout << "\n--- Etape 4 : arret de securite ---\n";
    ventTest = 25.5f;
    verifier(proche(w.p_disp(0, sc), 0.0), "25.5 m/s : 0 MW");

    // Le réseau verra l'éolienne comme un Producteur ou un Node.
    std::cout << "\n--- Etape 5 : polymorphisme ---\n";
    ventTest = 7.5f;
    const Producteur &p = w;
    verifier(proche(p.p_disp(0, sc), 5.0), "p_disp appelee via un Producteur");
    std::unique_ptr<Node> noeud = std::make_unique<Eolien>("W2", Power(40.0));
    verifier(noeud->getNom() == "W2", "acces au nom via un Node");
}

int main()
{
    std::cout << "\n===== QUANTITY =====\n";
    testQuantity();

    std::cout << "\n===== BATTERIE =====\n";
    testBatterie();

    std::cout << "\n===== PRODUCTEUR =====\n";
    testProducteur();

    std::cout << "\n===== PILOTABLE =====\n";
    testPilotable();

    std::cout << "\n===== THERMIQUE =====\n";
    testThermique();

    std::cout << "\n===== NONPILOTABLE =====\n";
    testNonPilotable();

    std::cout << "\n===== SOLAIRE =====\n";
    testSolaire();

    std::cout << "\n===== EOLIEN =====\n";
    testEolien();

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
