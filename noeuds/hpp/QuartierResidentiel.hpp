#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"

namespace pg
{
    class QuartierResidentiel : public Consommateur
    {
    public:
        QuartierResidentiel(const std::string &n, Power base, int priorite);
        Power demande(int t) const override;
    };
}
