#include <iostream>
#include <memory>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"
#include "noeuds/hpp/Hopital.hpp"
#include "noeuds/hpp/Node.hpp"
#include "test/outils.hpp"

using pg::Consommateur;
using pg::Hopital;
using pg::Node;
using pg::Power;

// =================================================================
//  TEST D'HOPITAL
// =================================================================
void testHopital()
{
    // HO1 dans Réseau.txt : base de 8 MW, priorité 1.
    Hopital h("HO1", Power(8.0), 1);
    verifier(h.getNom() == "HO1", "le nom est HO1");
    verifier(h.getPriorite() == 1, "la priorite est 1");
    verifier(proche(h.demande(3), 8.0), "3 h : 8 MW");
    verifier(proche(h.demande(12), 8.0), "12 h : 8 MW");
    verifier(proche(h.demande(5 * 24 + 12), 8.0), "samedi midi : 8 MW");
    bool constante = true;
    for (int t = 0; t < 168; ++t)
    {
        if (!proche(h.demande(t), 8.0))
            constante = false;
    }
    verifier(constante, "168 pas : toujours 8 MW");

    // Le réseau verra l'hôpital comme un Consommateur ou un Node.
    std::cout << "\n--- Polymorphisme ---\n";
    Consommateur &c = h;
    c.calculerDemande(12);
    c.setDelestage(Power(3.0));
    verifier(proche(c.demandeServie(), 5.0), "demande 8, deleste 3 : 5 MW servis");
    std::unique_ptr<Node> noeud = std::make_unique<Hopital>("HO2", Power(8.0), 1);
    verifier(noeud->getNom() == "HO2", "acces au nom via un Node");
}
