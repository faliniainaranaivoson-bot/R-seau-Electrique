#include <iostream>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"
#include "noeuds/hpp/Solaire.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/meteo.hpp"
#include "test/outils.hpp"

using pg::NonPilotable;
using pg::Power;
using pg::Scenario;
using pg::Solaire;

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
