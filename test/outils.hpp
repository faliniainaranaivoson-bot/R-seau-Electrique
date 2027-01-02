#pragma once

#include <cmath>    // std::abs
#include <iostream> // std::cout
#include "commun/hpp/Quantity.hpp"

// =================================================================
//  OUTILS DE TEST
// =================================================================
// Partagés par tous les fichiers de test. inline évite l'erreur « multiple
// definition » quand plusieurs .cpp incluent ce fichier.

// Compte les tests ratés. Une variable globale est tolérée dans les tests, mais
// pas dans le simulateur.
inline int echecs = 0;

// Affiche [OK] si la condition est vraie, [ECHEC] sinon, et compte les échecs
// pour le bilan final.
inline void verifier(bool condition, const char *nom)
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

// Même principe que proche(), mais pour un double (coût, émissions).
inline bool procheDouble(double valeur, double attendu)
{
    return std::abs(valeur - attendu) < 1e-4;
}
