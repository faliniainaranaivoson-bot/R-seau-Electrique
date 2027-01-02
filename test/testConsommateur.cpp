#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"
#include "test/outils.hpp"

using pg::Consommateur;
using pg::Power;

// =================================================================
//  CLASSE DE TEST
// =================================================================
// Consommateur est abstraite. Cette classe fille renvoie une demande que le test
// choisit, pour vérifier Consommateur sans dépendre d'un profil horaire.
class ConsommateurTest : public Consommateur
{
public:
    Power valeur;

    ConsommateurTest(const std::string &n, Power b, int priorite) : Consommateur(n, b, priorite), valeur(b) {}
    Power demande(int) const override { return valeur; }
};

// Renvoie true si le constructeur refuse ces valeurs avec une exception.
static bool creationRefusee(double base, int priorite)
{
    try
    {
        ConsommateurTest c("F1", Power(base), priorite);
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

// =================================================================
//  TEST DE CONSOMMATEUR
// =================================================================
void testConsommateur()
{
    std::cout << "\n--- Etape 1 : creation ---\n";
    verifier(std::is_abstract<Consommateur>::value, "Consommateur est abstraite");
    ConsommateurTest c("X1", Power(40.0), 2);
    verifier(c.getNom() == "X1", "le nom est X1");
    verifier(c.getPriorite() == 2, "la priorite est 2");
    verifier(proche(c.getDemande(), 0.0), "demande nulle au depart");
    verifier(proche(c.getDelestage(), 0.0), "delestage nul au depart");
    verifier(proche(c.demandeServie(), 0.0), "puissance servie nulle au depart");

    // Sans délestage, toute la demande est servie.
    std::cout << "\n--- Etape 2 : calculer la demande ---\n";
    c.calculerDemande(0);
    verifier(proche(c.getDemande(), 40.0), "demande de 40 MW");
    verifier(proche(c.demandeServie(), 40.0), "tout est servi : 40 MW");

    // On doit toujours avoir : servi + délesté = demande.
    std::cout << "\n--- Etape 3 : delestage ---\n";
    c.setDelestage(Power(15.0));
    verifier(proche(c.getDelestage(), 15.0), "delestage de 15 MW");
    verifier(proche(c.demandeServie(), 25.0), "il reste 25 MW servis");
    verifier(proche(c.getDemande(), 40.0), "la demande ne change pas");

    // La nouvelle valeur remplace l'ancienne : 10, et non 15 + 10 = 25.
    c.setDelestage(Power(10.0));
    verifier(proche(c.getDelestage(), 10.0), "delestage de 10 ensuite -> 10 MW, pas 25");
    c.setDelestage(Power(40.0));
    verifier(proche(c.demandeServie(), 0.0), "delestage = demande -> plus rien n'est servi");

    // On repasse par 0, sinon le délestage vaudrait déjà 40.
    c.setDelestage(Power(0.0));
    verifier(proche(c.demandeServie(), 40.0), "delestage annule -> 40 MW servis");
    c.setDelestage(Power(100.0));
    verifier(proche(c.getDelestage(), 40.0), "delestage de 100 -> limite a la demande = 40 MW");

    // Le délestage d'un pas ne doit pas rester au pas suivant.
    std::cout << "\n--- Etape 4 : pas suivant ---\n";
    c.valeur = Power(30.0);
    c.calculerDemande(1);
    verifier(proche(c.getDemande(), 30.0), "nouvelle demande : 30 MW");
    verifier(proche(c.getDelestage(), 0.0), "le delestage est remis a 0");

    std::cout << "\n--- Etape 5 : reset ---\n";
    c.setDelestage(Power(10.0));
    c.reset();
    verifier(proche(c.getDemande(), 0.0), "demande remise a 0");
    verifier(proche(c.getDelestage(), 0.0), "delestage remis a 0");

    std::cout << "\n--- Etape 6 : constructeur ---\n";
    verifier(creationRefusee(-40.0, 2), "base negative refusee");
    verifier(creationRefusee(40.0, 0), "priorite 0 refusee");
    verifier(creationRefusee(40.0, -1), "priorite negative refusee");
    verifier(!creationRefusee(40.0, 1), "priorite 1 acceptee");
    verifier(!creationRefusee(0.0, 1), "base nulle acceptee");

    std::cout << "\n--- Etape 7 : cas limites du delestage ---\n";
    // Tant que la demande n'est pas calculée, il n'y a rien à délester.
    ConsommateurTest n("X2", Power(40.0), 1);
    n.setDelestage(Power(10.0));
    verifier(proche(n.getDelestage(), 0.0), "delestage avant calculerDemande -> 0 MW");

    // La limite est la demande du pas (12), pas la puissance de base (40).
    n.valeur = Power(12.0);
    n.calculerDemande(0);
    n.setDelestage(Power(20.0));
    verifier(proche(n.getDelestage(), 12.0), "demande 12, delestage 20 -> limite a 12 MW");
    verifier(proche(n.demandeServie(), 0.0), "demande 12, delestage 20 -> 0 MW servi");

    // Après un reset, le consommateur doit pouvoir resservir normalement.
    n.reset();
    n.calculerDemande(0);
    verifier(proche(n.demandeServie(), 12.0), "apres reset puis calcul : 12 MW servis");

    // Délester un consommateur ne doit rien changer pour un autre.
    ConsommateurTest autre("X3", Power(25.0), 3);
    autre.calculerDemande(0);
    n.setDelestage(Power(5.0));
    verifier(proche(autre.demandeServie(), 25.0), "delester X2 ne change pas X3");

    // Grid l'utilise pour calculer les flux. Un consommateur prend : négatif.
    std::cout << "\n--- Etape 8 : injection nette ---\n";
    ConsommateurTest i("X4", Power(40.0), 2);
    verifier(procheDouble(i.injectionNette(), 0.0), "avant calculerDemande -> injection nette nulle");
    i.calculerDemande(0);
    verifier(procheDouble(i.injectionNette(), -40.0), "demande 40 -> injection nette de -40");
    // C'est la demande servie qui compte, pas la demande théorique.
    i.setDelestage(Power(15.0));
    verifier(procheDouble(i.injectionNette(), -25.0), "deleste 15 -> injection nette de -25");
}
