#pragma once

#include <string>

#include "commun/hpp/DynamicArray.hpp"

namespace pg
{
    class Scenario
    {
    private:
        DynamicArray<float> nuages;
        DynamicArray<float> vents;

    public:
        float n(int t) const;
        float v(int t) const;
        // TODO: à préciser - type de retour
        void load(std::string chemin);
    };
}
