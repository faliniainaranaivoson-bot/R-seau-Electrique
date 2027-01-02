#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"

namespace pg
{
    class Usine : public Consommateur
    {
    public:
        Usine(const std::string &n, Power base, int priorite);
        Power demande(int t) const override;
    };
}
