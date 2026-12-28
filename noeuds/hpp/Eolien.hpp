#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Pilotable.hpp"

namespace pg
{
    // TODO: à préciser - l'UML relie Éolien à Pilotable ; NonPilotable attendu ?
    class Eolien : public Pilotable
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
