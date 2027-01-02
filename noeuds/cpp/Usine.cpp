#include "noeuds/hpp/Usine.hpp"

namespace pg
{
    Usine::Usine(const std::string &n, Power b, int priorite) : Consommateur(n, b, priorite) {}

    // Pleine demande du lundi au vendredi, de 6 h à 22 h (22 h exclu), 30 % sinon
    Power Usine::demande(int t) const
    {
        // t % 24 heure
        //(t / 24) % 7 jour
        if (((t / 24) % 7) < 5 && (t % 24) >= 6 && (t % 24) < 22)
        {
            return base;
        }
        return base * 0.3;
    }
}
