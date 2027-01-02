#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/QuartierResidentiel.hpp"
#include "test/outils.hpp"

using pg::Power;
using pg::QuartierResidentiel;

// =================================================================
//  TEST DE QUARTIERRESIDENTIEL
// =================================================================
// Formule : base * (0.7 + 0.3 * cos(2 * pi * (h - 19) / 24))
void testQuartierResidentiel()
{
    // H1 dans Réseau.txt : base de 40 MW, priorité 2.
    const QuartierResidentiel q("H1", Power(40.0), 2);
    verifier(q.getNom() == "H1", "le nom est H1");
    verifier(q.getPriorite() == 2, "la priorite est 2");
    verifier(proche(q.demande(19), 40.0), "19 h : maximum, 40 MW");
    verifier(proche(q.demande(7), 16.0), "7 h : minimum, 40 * 0.4 = 16 MW");
    // Le cosinus vaut 0 à 1 h et à 13 h, puis 0.5 à 15 h et à 23 h.
    verifier(proche(q.demande(1), 28.0), "1 h : 40 * 0.7 = 28 MW");
    verifier(proche(q.demande(13), 28.0), "13 h : 40 * 0.7 = 28 MW");
    verifier(proche(q.demande(15), 34.0), "15 h : 40 * 0.85 = 34 MW");
    verifier(proche(q.demande(23), 34.0), "23 h : 40 * 0.85 = 34 MW");
    verifier(proche(q.demande(43), 40.0), "t = 43 : 19 h le lendemain, 40 MW");
    // Le cosinus vaut -0.5 à 3 h et à 11 h.
    verifier(proche(q.demande(3), 22.0), "3 h : 40 * 0.55 = 22 MW");
    verifier(proche(q.demande(11), 22.0), "11 h : 40 * 0.55 = 22 MW");
    // Passage de minuit : 23 h et 0 h se suivent, sans saut dans la courbe.
    verifier(proche(q.demande(24), 31.105829), "t = 24 : minuit, 31.11 MW");
    // Le profil est le même tous les jours, week-end compris.
    verifier(proche(q.demande(5 * 24 + 19), 40.0), "samedi 19 h : 40 MW, comme en semaine");

    // Sur la semaine, la demande reste entre 16 et 40 MW. Sur un jour, le cosinus
    // se compense : il reste 24 * 40 * 0.7 = 672 MWh.
    bool bornee = true;
    for (int t = 0; t < 168; ++t)
    {
        const double d = q.demande(t).getValue();
        if (d < 16.0 - 1e-4 || d > 40.0 + 1e-4)
            bornee = false;
    }
    verifier(bornee, "168 pas : toujours entre 16 et 40 MW");
    Power total;
    for (int t = 0; t < 24; ++t)
        total += q.demande(t);
    verifier(proche(total, 672.0), "total d'une journee : 672");
}
