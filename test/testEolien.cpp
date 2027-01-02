#include <iostream>
#include <memory>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Eolien.hpp"
#include "noeuds/hpp/Node.hpp"
#include "noeuds/hpp/Producteur.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/meteo.hpp"
#include "test/outils.hpp"

using pg::Eolien;
using pg::Node;
using pg::Power;
using pg::Producteur;
using pg::Scenario;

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
