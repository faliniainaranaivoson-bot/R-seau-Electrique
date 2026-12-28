#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"

namespace pg
{
    class Solaire : public NonPilotable
    {
    public:
        Power p_disp(int t, Scenario& sc) override;
    };
}
