#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Consommateur : public Node
    {
    protected:
        Power base;
        int prio;
        Power S;

    public:
        // TODO: à préciser - type de t (l'UML indique dmd(t))
        virtual Power dmd(int t) = 0;
        Power servi();
        virtual ~Consommateur() = default;
    };
}
