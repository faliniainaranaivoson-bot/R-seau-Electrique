#include "noeuds/hpp/Solaire.hpp"
#include "simulation/hpp/Scenario.hpp"
#include <algorithm>
#include <cmath>

namespace pg
//  t % 24 heure de la journée (t compte les heures depuis le début)
// sc.n(t) couverture nuageuse, entre 0 et 1
// 0 la nuit, maximum à midi
{
    Solaire::Solaire(const std::string &n, Power max) : NonPilotable(n, max) {}

    Power Solaire::p_disp(int t, const Scenario &sc) const
    {
        // constexpr double pi = 3.14159265358979323846;
        return pmax * std::max(0.0, std::sin(3.14159265358979323846 * ((t % 24) - 6.0) / 12.0)) * (1.0 - sc.n(t));
    }
}
