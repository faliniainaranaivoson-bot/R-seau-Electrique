#include "noeuds/hpp/QuartierResidentiel.hpp"
#include <cmath>

namespace pg
{
    QuartierResidentiel::QuartierResidentiel(const std::string &n, Power b, int priorite) : Consommateur(n, b, priorite) {}

    // Maximum à 19 h (base), minimum à 7 h (0.4 * base)
    Power QuartierResidentiel::demande(int t) const
    {
        return base * (0.7 + 0.3 * std::cos(2.0 * 3.14159265358979323846 * ((t % 24) - 19.0) / 24.0));
    }
}
