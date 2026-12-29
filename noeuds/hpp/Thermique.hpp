#pragma once

#include "noeuds/hpp/Pilotable.hpp"

namespace pg
{
    class Thermique : public Pilotable
    {
    public:
        Thermique(const std::string &n, Power max, Power p_initial, Power rampe, double cout, double emission);
    };
}
