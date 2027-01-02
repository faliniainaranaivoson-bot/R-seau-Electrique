#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"

namespace pg
{
    class Hopital : public Consommateur
    {
    public:
        Hopital(const std::string &n, Power base, int priorite);
        Power demande(int) const override;
    };
}
