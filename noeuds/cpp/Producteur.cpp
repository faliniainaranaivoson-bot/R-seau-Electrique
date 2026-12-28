#include "noeuds/hpp/Producteur.hpp"
#include <iostream>

namespace pg
{
    Producteur::Producteur(std::string n, Power p) : Node(n), pmax(p), P_inj{0} {}
}