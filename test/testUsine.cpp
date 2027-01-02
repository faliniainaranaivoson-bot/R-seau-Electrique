#include <iostream>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Usine.hpp"
#include "test/outils.hpp"

using pg::Power;
using pg::Usine;

// =================================================================
//  TEST D'USINE
// =================================================================
// Pleine demande en semaine de 6 h à 22 h (exclu), 30 % le reste du temps.
void testUsine()
{
    // F1 dans Réseau.txt : base de 30 MW, priorité 3.
    const Usine u("F1", Power(30.0), 3);
    verifier(u.getNom() == "F1", "le nom est F1");
    verifier(u.getPriorite() == 3, "la priorite est 3");

    std::cout << "\n--- Etape 1 : lundi ---\n";
    verifier(proche(u.demande(0), 9.0), "0 h : 30 * 0.3 = 9 MW");
    verifier(proche(u.demande(5), 9.0), "5 h : pas encore ouverte, 9 MW");
    verifier(proche(u.demande(6), 30.0), "6 h : ouverture, 30 MW");
    verifier(proche(u.demande(21), 30.0), "21 h : encore ouverte, 30 MW");
    verifier(proche(u.demande(22), 9.0), "22 h : fermeture, 9 MW");

    // Le jour vaut t / 24 : 4 pour vendredi, 5 pour samedi, 6 pour dimanche.
    std::cout << "\n--- Etape 2 : week-end ---\n";
    verifier(proche(u.demande(4 * 24 + 12), 30.0), "vendredi midi : 30 MW");
    verifier(proche(u.demande(5 * 24 + 12), 9.0), "samedi midi : 9 MW");
    verifier(proche(u.demande(6 * 24 + 12), 9.0), "dimanche midi : 9 MW");
    verifier(proche(u.demande(7 * 24 + 12), 30.0), "lundi suivant, midi : 30 MW");

    // Les erreurs se cachent souvent là où le jour et l'heure changent ensemble.
    std::cout << "\n--- Etape 3 : limites du week-end ---\n";
    verifier(proche(u.demande(4 * 24 + 21), 30.0), "vendredi 21 h : encore ouverte, 30 MW");
    verifier(proche(u.demande(4 * 24 + 22), 9.0), "vendredi 22 h : fermeture, 9 MW");
    verifier(proche(u.demande(5 * 24), 9.0), "samedi 0 h : 9 MW");
    verifier(proche(u.demande(5 * 24 + 6), 9.0), "samedi 6 h : pas d'ouverture, 9 MW");
    verifier(proche(u.demande(167), 9.0), "t = 167 : dernier pas, dimanche 23 h, 9 MW");
    verifier(proche(u.demande(7 * 24 + 6), 30.0), "lundi suivant, 6 h : ouverture, 30 MW");

    // 5 jours * 16 h = 80 h ouvertes et 88 h fermées : 80 * 30 + 88 * 9 = 3192.
    Power total;
    for (int t = 0; t < 168; ++t)
        total += u.demande(t);
    verifier(proche(total, 3192.0), "total de la semaine : 3192");
}
