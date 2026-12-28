#pragma once

#include <string>

#include "commun/hpp/Quantity.hpp"

namespace pg
{
    class Node;

    class Line
    {
    private:
        std::string nom;
        Power capacite;
        Node* n1;
        Node* n2;
        Power flux;
        float tau;

    public:
        Power calcFlux();
        float tauCharge();
        bool surchargee();
    };
}
