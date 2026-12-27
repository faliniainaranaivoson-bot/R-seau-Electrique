#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Consommateur.hpp"

class Hopital : public Consommateur {
public:
    Power dmd(int t) override;
};
