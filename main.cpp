// Test des classes en cours : Consommateur, QuartierResidentiel, Usine et Hopital.
// Les tests des classes terminées sont dans tests.cpp.

#include <cmath>     // std::abs
#include <iostream>  // std::cout
#include <memory>    // std::unique_ptr
#include <stdexcept> // std::invalid_argument
#include <string>
#include <type_traits> // std::is_abstract
#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"
#include "noeuds/hpp/Hopital.hpp"
#include "noeuds/hpp/QuartierResidentiel.hpp"
#include "noeuds/hpp/Usine.hpp"

// Ces using évitent d'écrire pg:: devant chaque type.
using pg::Consommateur;
using pg::Hopital;
using pg::Node;
using pg::Power;
using pg::QuartierResidentiel;
using pg::Usine;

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
bool creationRefusee(double base, int priorite)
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
}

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

// =================================================================
//  TEST DES TROIS CONSOMMATEURS ENSEMBLE
// =================================================================
// Le réseau parcourra ses consommateurs sans connaître leur type : chacun doit
// répondre avec son propre profil.
Power demandeTotale(Consommateur *const consommateurs[], int nombre, int t)
{
    Power total;
    for (int i = 0; i < nombre; ++i)
    {
        consommateurs[i]->calculerDemande(t);
        total += consommateurs[i]->getDemande();
    }
    return total;
}

void testEnsemble()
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

int main()
{
    std::cout << "\n===== CONSOMMATEUR =====\n";
    testConsommateur();

    std::cout << "\n===== QUARTIER RESIDENTIEL =====\n";
    testQuartierResidentiel();

    std::cout << "\n===== USINE =====\n";
    testUsine();

    std::cout << "\n===== HOPITAL =====\n";
    testHopital();

    std::cout << "\n===== LES TROIS ENSEMBLE =====\n";
    testEnsemble();

    std::cout << '\n'
              << echecs << " echec(s)\n";
    // Par convention, 0 signifie que tout va bien. Toute autre valeur signale
    // au moins un échec.
    return echecs == 0 ? 0 : 1;
}
