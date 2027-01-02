#include <iostream>
#include <memory>
#include <string>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"
#include "noeuds/hpp/Producteur.hpp"
#include "noeuds/hpp/Thermique.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/outils.hpp"

using pg::Node;
using pg::Power;
using pg::Producteur;
using pg::Scenario;
using pg::Thermique;

// =================================================================
//  CLASSE DE TEST
// =================================================================
// Thermique est encore abstraite, car p_disp n'est pas codée. Cette classe fille
// ajoute un p_disp simplifié pour pouvoir créer des objets. Tout le reste du
// code testé est bien celui de Thermique.
class ThermiqueTest : public Thermique
{
public:
    ThermiqueTest(const std::string &n, Power max, Power initial, Power rampe, double cout, double emission)
        : Thermique(n, max, initial, rampe, cout, emission) {}
    Power p_disp(int, const Scenario &) const override { return pmax; }
};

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

    // Ici on crée une vraie Thermique, sans passer par ThermiqueTest.
    // C3 part de 10 avec une rampe de 5.
    std::cout << "\n--- Etape 3 : puissance disponible ---\n";
    const Scenario sc;
    const Thermique c3("C3", Power(30.0), Power(10.0), Power(5.0), 40.0, 0.95);
    const Producteur &p3 = c3;
    verifier(proche(p3.p_disp(0, sc), 15.0), "initiale 10 + rampe 5 : 15 MW disponibles");
}
