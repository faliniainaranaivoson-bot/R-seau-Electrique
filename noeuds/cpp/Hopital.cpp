#include "noeuds/hpp/Hopital.hpp"

namespace pg
{
    Hopital::Hopital(const std::string &n, Power b, int priorite) : Consommateur(n, b, priorite) {}

    // Demande constante, jour et nuit
    Power Hopital::demande(int) const
    {
        return base;
    }
}
