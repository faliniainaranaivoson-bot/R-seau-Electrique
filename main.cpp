// Test des classes en cours : NonPilotable, Solaire et Eolien.
// Les tests des classes terminées sont dans tests.cpp.

#include <cmath>    // std::abs
#include <iostream> // std::cout
#include <memory>   // std::unique_ptr
#include <string>
#include <type_traits> // std::is_abstract
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Eolien.hpp"
#include "noeuds/hpp/NonPilotable.hpp"
#include "noeuds/hpp/Solaire.hpp"
#include "simulation/hpp/Scenario.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Eolien;
using pg::Node;
using pg::NonPilotable;
using pg::Power;
using pg::Producteur;
using pg::Scenario;
using pg::Solaire;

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
