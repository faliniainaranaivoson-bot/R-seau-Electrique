#pragma once

#include <string>

#include "commun/hpp/Quantity.hpp"
#include "strategies/hpp/SheddingPolicy.hpp"

namespace pg
{
    class Prioritaire : public SheddingPolicy
    {
    public:
        void delester(Grid &grid, Power deficit, int t) override;
        std::string nom() override;
    };
}
