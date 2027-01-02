#include "noeuds/hpp/Consommateur.hpp"
#include <algorithm>
#include <stdexcept>

namespace pg
{
    Consommateur::Consommateur(const std::string &n, Power b, int priorite) : Node(n), base(b), priorite(priorite)
    {
        if (priorite < 1)
        {
            throw std::invalid_argument(n + " : la priorite doit etre superieure ou egale a 1");
        }
    }

    void Consommateur::calculerDemande(int t)
    {
        demande_courante = demande(t);
        delestage = Power(0.0);
    }

    void Consommateur::setDelestage(Power p)
    {
        delestage = std::max(Power(0.0), std::min(p, demande_courante));
    }

    void Consommateur::reset()
    {
        demande_courante = Power(0.0);
        delestage = Power(0.0);
    }

    Power Consommateur::demandeServie() const { return demande_courante - delestage; }

    Power Consommateur::getDemande() const { return demande_courante; }

    Power Consommateur::getDelestage() const { return delestage; }

    int Consommateur::getPriorite() const { return priorite; }

    // 0.0 - x et non -x, pour ne pas afficher "-0" quand rien n'est servi
    double Consommateur::injectionNette() const { return 0.0 - demandeServie().getValue(); }
}
