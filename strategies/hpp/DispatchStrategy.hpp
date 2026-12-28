#pragma once

#include <string>

namespace pg
{
    class Grid;
    class Scenario;

    class DispatchStrategy
    {
    public:
        virtual void repartir(Grid& grid, Scenario& scenario, int t) = 0;
        virtual std::string nom() = 0;
        virtual ~DispatchStrategy() = default;
    };
}
