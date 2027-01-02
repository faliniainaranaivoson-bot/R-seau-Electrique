#include "noeuds/hpp/Thermique.hpp"

namespace pg
{
    Thermique::Thermique(const std::string &n, Power max, Power p_initial, Power rampe, double cout, double emission) : Pilotable(n, max, p_initial, rampe, cout, emission) {}
}
