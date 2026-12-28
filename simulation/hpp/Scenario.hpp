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
        float n(int t);
        float v(int t);
        // TODO: à préciser - type de retour
        void load(std::string chemin);
    };
}
