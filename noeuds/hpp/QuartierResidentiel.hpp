#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"

namespace pg
{
    class QuartierResidentiel : public Consommateur
    {
    public:
        Power dmd(int t) override;
    };
}
