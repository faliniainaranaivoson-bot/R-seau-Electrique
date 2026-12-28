#pragma once

#include <string>

#include "commun/hpp/Quantity.hpp"

namespace pg
{
    class Grid;

    class SheddingPolicy
    {
    public:
        virtual void delester(Grid& grid, Power deficit, int t) = 0;
        virtual std::string nom() = 0;
        virtual ~SheddingPolicy() = default;
    };
}
