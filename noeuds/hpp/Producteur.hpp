#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Scenario;

    class Producteur : public Node
    {
    protected:
        Power pmax;
        Power P_inj;

    public:
        Producteur(std::string n, Power p);
        virtual Power p_disp(int t, Scenario &sc) = 0;
        virtual bool pilotable() = 0;
        virtual ~Producteur() = default;
    };

}
