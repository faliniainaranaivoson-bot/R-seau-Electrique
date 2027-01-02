#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"

namespace pg
{
    class Eolien : public NonPilotable
    {
    private:
        const double vin = 3.0;
        const double vr = 12.0;
        const double vout = 25.0;

    public:
        Eolien(const std::string &n, Power max);
        Power p_disp(int t, const Scenario &sc) const override;
    };
}
