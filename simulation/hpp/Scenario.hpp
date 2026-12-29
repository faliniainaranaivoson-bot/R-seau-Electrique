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
        static const int NB_PAS = 168;
        float n(int t) const; // couverture nuageuse au pas t
        float v(int t) const ; // vitesse du vent au pas t
        
        void load(const std::string &chemin);
    };
}
