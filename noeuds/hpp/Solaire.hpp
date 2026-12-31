#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"

namespace pg
{
    class Solaire : public NonPilotable
    {
    public:
        Solaire(const std::string &n, Power max);
        Power p_disp(int t, const Scenario &sc) const override;
    };
}
