// Tests des classes déjà terminées : Quantity et Batterie.
// Ce fichier est un programme à part, avec son propre main. Il ne faut donc pas
// le compiler avec main.cpp, qui contient le test de la classe en cours.
//
// Pour le lancer, depuis la racine du projet :
//   g++ -std=c++17 -I. tests.cpp noeuds/cpp/Node.cpp noeuds/cpp/Batterie.cpp -o tests.exe
//   .\tests.exe

#include <cmath>    // std::abs
#include <iostream> // std::cout
#include <memory>   // std::unique_ptr
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Batterie.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Batterie;
using pg::Duration;
using pg::Energy;
using pg::Node;
using pg::Power;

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
    // Le constructeur de Quantity remplace une valeur négative par 0 et affiche
    // un message. Les messages d'erreur sont donc normaux dans cette étape.
    std::cout << "\n--- Etape 7 : valeurs negatives (messages d'erreur attendus) ---\n";
    const Power negative(-5.0);
    std::cout << '\n';
    verifier(proche(negative, 0.0), "Power(-5) vaut 0");

    // operator- crée son résultat avec le constructeur : -20 devient donc 0.
    const Power difference = Power(10.0) - Power(30.0);
    std::cout << '\n';
    verifier(proche(difference, 0.0), "10 - 30 vaut 0");

    // operator-= modifie value directement, sans passer par le constructeur.
    // Il fait donc sa propre vérification, sans afficher de message.
    Power p(10.0);
    p -= Power(30.0);
    // std::cout << p;
    verifier(proche(p, 0.0), "10 -= 30 vaut 0, comme 10 - 30");

    // =================================================================
    //  ÉTAPE 8 : CAS LIMITES DU STOCK
    // =================================================================
    // Quoi qu'il arrive, le stock doit rester inférieur ou égal à la capacité.
    std::cout << "\n--- Etape 8 : failles connues ---\n";

    // Le stock de départ (150) dépasse la capacité (100) : le constructeur doit
    // le ramener à 100 et afficher un message.
    Batterie tropPleine("F1", Power(25.0), Energy(100.0), Energy(150.0));
    verifier(tropPleine.Etat().getValue() <= 100.0, "stock initial 150 ramene a la capacite");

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

int main()
{
    std::cout << "\n===== QUANTITY =====\n";
    testQuantity();

    std::cout << "\n===== BATTERIE =====\n";
    testBatterie();

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
