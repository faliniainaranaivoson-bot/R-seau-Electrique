#include <iostream>
#include <string>
#include <type_traits>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"
#include "simulation/hpp/Scenario.hpp"
#include "test/outils.hpp"

using pg::NonPilotable;
using pg::Power;
using pg::Scenario;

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
