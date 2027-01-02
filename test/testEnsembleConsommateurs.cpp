#include <iostream>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"
#include "noeuds/hpp/Hopital.hpp"
#include "noeuds/hpp/QuartierResidentiel.hpp"
#include "noeuds/hpp/Usine.hpp"
#include "test/outils.hpp"

using pg::Consommateur;
using pg::Hopital;
using pg::Power;
using pg::QuartierResidentiel;
using pg::Usine;

// =================================================================
//  TEST DES TROIS CONSOMMATEURS ENSEMBLE
// =================================================================
// Le réseau parcourra ses consommateurs sans connaître leur type : chacun doit
// répondre avec son propre profil.
static Power demandeTotale(Consommateur *const consommateurs[], int nombre, int t)
{
    Power total;
    for (int i = 0; i < nombre; ++i)
    {
        consommateurs[i]->calculerDemande(t);
        total += consommateurs[i]->getDemande();
    }
    return total;
}

void testEnsembleConsommateurs()
{
    QuartierResidentiel q("H1", Power(40.0), 2);
    Usine u("F1", Power(30.0), 3);
    Hopital h("HO1", Power(8.0), 1);
    Consommateur *const tous[] = {&q, &u, &h};

    std::cout << "\n--- Etape 1 : demande totale ---\n";
    verifier(proche(demandeTotale(tous, 3, 7), 54.0), "lundi 7 h : 16 + 30 + 8 = 54 MW");
    verifier(proche(demandeTotale(tous, 3, 5 * 24 + 13), 45.0), "samedi 13 h : 28 + 9 + 8 = 45 MW");
    verifier(proche(demandeTotale(tous, 3, 19), 78.0), "lundi 19 h : 40 + 30 + 8 = 78 MW");

    // Il manque 35 MW à 19 h. On déleste à la main, de la priorité 3 à la 1 :
    // setDelestage se limite seul à la demande, le reste passe au suivant.
    std::cout << "\n--- Etape 2 : deficit de 35 MW ---\n";
    Power deficit(35.0);
    Consommateur *const ordre[] = {&u, &q, &h};
    for (Consommateur *c : ordre)
    {
        c->setDelestage(deficit);
        deficit -= c->getDelestage();
    }
    verifier(proche(deficit, 0.0), "le deficit est entierement couvert");
    verifier(proche(u.demandeServie(), 0.0), "usine (priorite 3) : coupee, 0 MW servi");
    verifier(proche(q.demandeServie(), 35.0), "quartier (priorite 2) : 40 - 5 = 35 MW servis");
    verifier(proche(h.demandeServie(), 8.0), "hopital (priorite 1) : protege, 8 MW servis");
}
