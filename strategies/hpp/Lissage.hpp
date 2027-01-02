#pragma once

#include <string>

#include "strategies/hpp/DispatchStrategy.hpp"

namespace pg
{
    class Lissage : public DispatchStrategy
    {
    public:
        void repartir(Grid &grid, Scenario &scenario, int t) override;
        std::string nom() override;
    };
}
