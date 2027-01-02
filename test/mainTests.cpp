// Lance tous les tests des classes terminées, un fichier testXxx.cpp par classe.
// C'est un programme à part, avec son propre main : ne pas le compiler avec le
// main.cpp de la racine.
//
// Pour le lancer, depuis la racine du projet : .\build_tests.bat
//
// Pour ajouter une classe : créer test/testXxx.cpp, puis déclarer et appeler sa
// fonction ici.

#include <iostream>
#include "test/outils.hpp"

void testQuantity();
void testBatterie();
void testProducteur();
void testPilotable();
void testThermique();
void testNonPilotable();
void testSolaire();
void testEolien();
void testConsommateur();
void testQuartierResidentiel();
void testUsine();
void testHopital();
void testEnsembleConsommateurs();
void testFlux();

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

    std::cout << "\n===== CONSOMMATEUR =====\n";
    testConsommateur();

    std::cout << "\n===== QUARTIER RESIDENTIEL =====\n";
    testQuartierResidentiel();

    std::cout << "\n===== USINE =====\n";
    testUsine();

    std::cout << "\n===== HOPITAL =====\n";
    testHopital();

    std::cout << "\n===== LES TROIS ENSEMBLE =====\n";
    testEnsembleConsommateurs();

    std::cout << "\n===== FLUX =====\n";
    testFlux();

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
