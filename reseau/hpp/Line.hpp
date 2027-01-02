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

    public:
        Line(const std::string &nom, Node *n1, Node *n2, Power capacite);
        void setFlux(double somme);
        std::string getNom() const;
        Node* getN1() const;
        Node* getN2() const;
        Power getCapacite() const;
        Power getFlux() const;
        double tauCharge() const; // flux / capacité
        bool surchargee() const;
    };
}
