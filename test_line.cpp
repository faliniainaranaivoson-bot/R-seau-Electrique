#include "noeuds/hpp/Jonction.hpp"
#include "reseau/hpp/Line.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    pg::Jonction a("J0"), b("J1");
    pg::Line l("L2", &a, &b, pg::Power(50));

    l.setFlux(-60); // le sous-arbre consomme plus qu'il ne produit
    assert(l.getFlux() == pg::Power(60));
    assert(l.tauCharge() == 1.2 && l.surchargee());

    l.setFlux(50); // pile à la capacité : pas surchargée
    assert(!l.surchargee());

    bool refuse = false;
    try { pg::Line x("X", &a, nullptr, pg::Power(10)); }
    catch (const std::invalid_argument &) { refuse = true; }
    assert(refuse);

    std::cout << "Line : OK\n";
}