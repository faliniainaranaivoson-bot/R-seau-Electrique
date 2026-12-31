#include "noeuds/hpp/Eolien.hpp"
#include "simulation/hpp/Scenario.hpp"
#include <algorithm>
#include <cmath>

namespace pg
{
    Eolien::Eolien(const std::string &n, Power max) : NonPilotable(n, max) {}
    Power Eolien::p_disp(int t, const Scenario &sc) const
    {
        if (sc.v(t) < vin || sc.v(t) > vout)
        {
            return Power(0.0);
        }
        else if (sc.v(t) >= vr)
        {
            return pmax;
        }
        else
        {
            return Power(pmax * ((sc.v(t) - vin) / (vr - vin)) * ((sc.v(t) - vin) / (vr - vin)) * ((sc.v(t) - vin) / (vr - vin)));
        }
    }
}
