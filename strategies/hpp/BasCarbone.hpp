#pragma once

#include <string>

#include "strategies/hpp/DispatchStrategy.hpp"

namespace pg
{
    class BasCarbone : public DispatchStrategy
    {
    public:
        void repartir(Grid &grid, Scenario &scenario, int t) override;
        std::string nom() override;
    };
}
