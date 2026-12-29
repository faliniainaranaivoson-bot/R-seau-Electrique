#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/NonPilotable.hpp"

namespace pg
{
    class Eolien : public NonPilotable
    {
    private:
        // TODO: à préciser - visibilité absente de l'UML
        float vin;
        float vr;
        float vout;

    public:
        Power p_disp(int t, Scenario& sc) override;
    };
}
