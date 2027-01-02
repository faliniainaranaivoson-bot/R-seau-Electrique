#include <iostream>
#include <memory>
#include <utility> // std::move
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Batterie.hpp"
#include "noeuds/hpp/Eolien.hpp"
#include "noeuds/hpp/Hopital.hpp"
#include "noeuds/hpp/Jonction.hpp"
#include "noeuds/hpp/QuartierResidentiel.hpp"
#include "noeuds/hpp/Solaire.hpp"
#include "noeuds/hpp/Usine.hpp"
#include "reseau/hpp/Grid.hpp"
#include "test/outils.hpp"

using pg::Batterie;
using pg::Duration;
using pg::Energy;
using pg::Eolien;
using pg::Grid;
using pg::Hopital;
using pg::Jonction;
using pg::Power;
using pg::QuartierResidentiel;
using pg::Solaire;
using pg::Usine;

// =================================================================
//  TEST DES FLUX AVEC DE VRAIS NOEUDS
// =================================================================
// Grid est testée à part avec de faux noeuds. Ici, on vérifie que les vraies
// classes lui donnent la bonne puissance. Réseau de Réseau.txt, sans G1 ni C1 :
//   J0 --L2-- J1 : S1 (L3), W1 (L4), B1 (L5)
//   J0 --L6-- J2 : H1 (L7), F1 (L8), HO1 (L9)
void testFlux()
{
    const Duration dt(1.0);
    Grid g;

    // La Grid devient propriétaire des noeuds. On garde des pointeurs pour les
    // commander : ils restent valides tant que g existe.
    auto s1 = std::make_unique<Solaire>("S1", Power(50.0));
    auto w1 = std::make_unique<Eolien>("W1", Power(40.0));
    auto b1 = std::make_unique<Batterie>("B1", Power(25.0), Energy(100.0), Energy(50.0));
    auto h1 = std::make_unique<QuartierResidentiel>("H1", Power(40.0), 2);
    auto f1 = std::make_unique<Usine>("F1", Power(30.0), 3);
    auto ho1 = std::make_unique<Hopital>("HO1", Power(8.0), 1);
    Solaire *s = s1.get();
    Eolien *w = w1.get();
    Batterie *b = b1.get();
    Usine *f = f1.get();

    // Lundi 19 h : 40 + 30 + 8 = 78 MW demandés.
    h1->calculerDemande(19);
    f1->calculerDemande(19);
    ho1->calculerDemande(19);

    g.addNode(std::make_unique<Jonction>("J0"));
    g.addNode(std::make_unique<Jonction>("J1"));
    g.addNode(std::make_unique<Jonction>("J2"));
    g.addNode(std::move(s1));
    g.addNode(std::move(w1));
    g.addNode(std::move(b1));
    g.addNode(std::move(h1));
    g.addNode(std::move(f1));
    g.addNode(std::move(ho1));
    g.addLine("L2", "J0", "J1", Power(50.0)); // ligne 0
    g.addLine("L3", "J1", "S1", Power(60.0)); // ligne 1
    g.addLine("L4", "J1", "W1", Power(50.0)); // ligne 2
    g.addLine("L5", "J1", "B1", Power(30.0)); // ligne 3
    g.addLine("L6", "J0", "J2", Power(80.0)); // ligne 4
    g.addLine("L7", "J2", "H1", Power(50.0)); // ligne 5
    g.addLine("L8", "J2", "F1", Power(40.0)); // ligne 6
    g.addLine("L9", "J2", "HO1", Power(10.0)); // ligne 7

    std::cout << "\n--- Etape 1 : batterie en decharge ---\n";
    s->setInjection(Power(25.0));
    w->setInjection(Power(10.0));
    b->setDecharge(Power(5.0), dt);
    g.calculerFlux();
    verifier(proche(g.ligne(1).getFlux(), 25.0), "L3 (solaire) : 25 MW");
    verifier(proche(g.ligne(2).getFlux(), 10.0), "L4 (eolien) : 10 MW");
    verifier(proche(g.ligne(3).getFlux(), 5.0), "L5 (batterie) : 5 MW");
    verifier(proche(g.ligne(0).getFlux(), 40.0), "L2 : 25 + 10 + 5 = 40 MW");
    verifier(proche(g.ligne(5).getFlux(), 40.0), "L7 (quartier) : 40 MW");
    verifier(proche(g.ligne(6).getFlux(), 30.0), "L8 (usine) : 30 MW");
    verifier(proche(g.ligne(7).getFlux(), 8.0), "L9 (hopital) : 8 MW");
    verifier(proche(g.ligne(4).getFlux(), 78.0), "L6 : 40 + 30 + 8 = 78 MW");

    // En charge, la batterie prend une partie de la production de J1.
    std::cout << "\n--- Etape 2 : batterie en charge ---\n";
    b->setCharge(Power(20.0), dt);
    g.calculerFlux();
    verifier(proche(g.ligne(3).getFlux(), 20.0), "L5 (batterie) : 20 MW");
    verifier(proche(g.ligne(0).getFlux(), 15.0), "L2 : 25 + 10 - 20 = 15 MW");

    std::cout << "\n--- Etape 3 : delestage de l'usine ---\n";
    f->setDelestage(Power(30.0));
    g.calculerFlux();
    verifier(proche(g.ligne(6).getFlux(), 0.0), "L8 (usine) : 0 MW");
    verifier(proche(g.ligne(4).getFlux(), 48.0), "L6 : 40 + 8 = 48 MW");

    std::cout << "\n--- Etape 4 : surcharge de L2 ---\n";
    verifier(!g.ligne(0).surchargee(), "15 MW sur 50 : pas de surcharge");
    s->setInjection(Power(50.0));
    b->setDecharge(Power(5.0), dt);
    g.calculerFlux();
    verifier(procheDouble(g.ligne(0).tauCharge(), 1.3), "65 MW sur 50 : taux de 1.3");
    verifier(g.ligne(0).surchargee(), "L2 est surchargee");
}
