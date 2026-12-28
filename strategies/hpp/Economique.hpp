#pragma once

#include <string>

#include "strategies/hpp/DispatchStrategy.hpp"

namespace pg
{
    class Economique : public DispatchStrategy
    {
    public:
        // TODO: à préciser - redéfinitions non dessinées dans l'UML, requises par les = 0 du parent
        void repartir(Grid& grid, Scenario& scenario, int t) override;
        std::string nom() override;
    };
}
