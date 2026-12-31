#include "noeuds/hpp/Jonction.hpp"
#include "reseau/hpp/Grid.hpp"
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>

// Faux nœud -- on choisit sa puissance sans attendre les vraies classes
struct Faux : pg::Node {
    double p;
    Faux(const std::string &nom, double p) : pg::Node(nom), p(p) {}
    double injectionNette() const override { return p; }
};

void remplir(pg::Grid &g) {
    g.addNode(std::make_unique<pg::Jonction>("J0"));
    g.addNode(std::make_unique<pg::Jonction>("J1"));
    g.addNode(std::make_unique<Faux>("S1", 20));
    g.addNode(std::make_unique<Faux>("H1", -50));
    g.addLine("L1", "J0", "J1", pg::Power(25));
    g.addLine("L2", "S1", "J1", pg::Power(60)); // ordre inversé exprès
    g.addLine("L3", "J1", "H1", pg::Power(80));
}

bool refuse(pg::Grid &g) {
    try { g.calculerFlux(); } catch (const std::runtime_error &) { return true; }
    return false;
}

int main() {
    pg::Grid g;
    remplir(g);
    g.calculerFlux();
    assert(g.ligne(0).getFlux() == pg::Power(30)); // |20 - 50|
    assert(g.ligne(0).surchargee());
    assert(g.ligne(1).getFlux() == pg::Power(20));
    assert(g.ligne(2).getFlux() == pg::Power(50));

    pg::Grid boucle;
    remplir(boucle);
    boucle.addLine("L4", "J0", "H1", pg::Power(10));
    assert(refuse(boucle));

    pg::Grid isole;
    remplir(isole);
    isole.addNode(std::make_unique<pg::Jonction>("J9"));
    assert(refuse(isole));

    bool inconnu = false;
    try { g.addLine("L9", "J0", "XX", pg::Power(1)); }
    catch (const std::runtime_error &) { inconnu = true; }
    assert(inconnu);

    std::cout << "Grid : OK\n";
}