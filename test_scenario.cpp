#include "simulation/hpp/Scenario.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>

// Vrai si load() refuse le fichier
bool refuse(pg::Scenario &s, const char *chemin) {
    try { s.load(chemin); } catch (const std::runtime_error &) { return true; }
    return false;
}

int main() {
    pg::Scenario s;
    s.load("scenario.csv");
    assert(s.n(0) == 0.39f && s.v(0) == 1.8f);
    assert(s.n(1) == 0.37f);

    assert(refuse(s, "fichier_absent.csv"));

    std::ofstream("faux.csv") << "heure;nuages;vent\n0;abc;1\n";
    assert(refuse(s, "faux.csv"));
    std::remove("faux.csv");

    assert(s.n(0) == 0.39f); // un échec ne détruit pas les données chargées

    std::cout << "Scenario : OK\n";
}