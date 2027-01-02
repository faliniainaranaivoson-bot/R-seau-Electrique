// Test de la classe en cours.
// Les tests des classes terminées sont dans le dossier test/ (un fichier par
// classe) et se lancent avec build_tests.bat.

#include <iostream>
#include "test/outils.hpp" // verifier, proche, procheDouble, echecs

// =================================================================
//  TEST DE LA CLASSE EN COURS
// =================================================================
// Écrire ici une fonction testXxx(), puis l'appeler dans main. Ajouter aussi le
// .cpp de la classe dans build.bat.

int main()
{
    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
