#include "noeuds/hpp/NonPilotable.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>
namespace pg
{
    NonPilotable::NonPilotable(const std::string &n, Power max) : Producteur(n, max) {}

    bool NonPilotable::pilotable() const
    {
        return false;
    }

    Power NonPilotable::getPdisp() const { return p_disponible; }

    Power NonPilotable::getPecr() const { return p_ecr; }

    void NonPilotable::calculerDisponible(int t, const Scenario &sc)
    {
        p_disponible = p_disp(t, sc);
        p_inj = p_disponible;
        p_ecr = Power(0.0);
    }

    void NonPilotable::ecreter(Power cible)
    {
        if (cible < Power(0.0))
        {
            p_inj = Power(0.0);
        }
        else if (cible > p_disponible)
        {
            p_inj = p_disponible;
        }
        else
        {
            p_inj = cible;
        }

        p_ecr = p_disponible - p_inj;
    }
    void NonPilotable::reset()
    {
        p_disponible = Power(0.0);
        p_inj = Power(0.0);
        p_ecr = Power(0.0);
    }
}
