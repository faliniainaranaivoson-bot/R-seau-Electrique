#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"
#include "noeuds/hpp/Producteur.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/outils.hpp"

using pg::Node;
using pg::Power;
using pg::Producteur;
using pg::Scenario;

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

    // =================================================================
    //  ÉTAPE 7 : INJECTION NETTE
    // =================================================================
    // Grid l'utilise pour calculer les flux. Un producteur fournit : positif.
    std::cout << "\n--- Etape 7 : injection nette ---\n";
    s.setInjection(Power(20.0));
    verifier(procheDouble(s.injectionNette(), 20.0), "injecte 20 -> injection nette de +20");
    s.setInjection(Power(0.0));
    verifier(procheDouble(s.injectionNette(), 0.0), "a l'arret -> injection nette nulle");
}
