#include <cmath>    // std::abs
#include <iostream> // std::cout
#include <memory>   // std::unique_ptr
#include <string>
#include <type_traits> // std::is_abstract
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Producteur.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Node;
using pg::Power;
using pg::Producteur;
using pg::Scenario;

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
//  CLASSE DE TEST
// =================================================================
// Producteur est abstraite : p_disp et pilotable sont virtuelles pures (= 0),
// donc on ne peut pas créer de Producteur directement. On écrit ici une classe
// fille minimale, qui sert seulement à tester le code hérité de Producteur.
// Elle remplace Solaire, Eolien et Thermique, qui ne sont pas encore codées.
class ProducteurTest : public Producteur
{
private:
    bool estPilotable;

public:
    ProducteurTest(std::string n, Power p, bool pilotable) : Producteur(n, p), estPilotable(pilotable) {}

    // Version simplifiée : toute la puissance max est toujours disponible.
    // Les paramètres n'ont pas de nom, car ils ne sont pas utilisés.
    Power p_disp(int, Scenario &) override { return pmax; }
    bool pilotable() const override { return estPilotable; }
};

int main()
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
    // setInjection ne vérifie pas les négatifs elle-même : c'est le constructeur
    // de Quantity qui remplace -20 par 0 et affiche un message.
    std::cout << "\n--- Etape 4 : puissance negative (un message d'erreur attendu) ---\n";
    s.setInjection(Power(-20.0));
    std::cout << '\n';
    verifier(proche(s.p_inj_actuelle(), 0.0), "demande -20 -> injecte 0 MW");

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

    // p_disp n'est pas testée : elle a besoin d'un Scenario, et cette classe ne
    // compile pas encore (elle dépend de DynamicArray).

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
