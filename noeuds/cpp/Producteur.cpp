#include "noeuds/hpp/Producteur.hpp"
#include <iostream>

namespace pg
{
    Producteur::Producteur(const std::string &n, Power p) : Node(n), pmax(p), p_inj{0} {}

    void Producteur::setInjection(Power p)
    {
        if (p > pmax)
        {
            std::cerr << "La puissance a injecter ne doit pas être supérieur au maximum \n";
            p_inj = pmax;
            return;
        }
        p_inj = p;
    }
    Power Producteur::p_inj_actuelle() const
    {
        return p_inj;
    }

    double Producteur::injectionNette() const { return p_inj.getValue(); }
}