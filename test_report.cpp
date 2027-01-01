#include "simulation/hpp/Report.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

int main() {
    pg::ligne_csv l; // une heure inventée
    l.solaire = pg::Power(30);
    l.gaz = pg::Power(10);
    l.delestee = pg::Power(5);
    l.cout = 900;
    l.surchargees = 2;

    pg::Report r;
    r.enregistrer(0, l);
    r.enregistrer(1, l);

    std::ostringstream s;
    r.afficherResume(s);
    assert(s.str().find("Energie solaire : 60 MWh") != std::string::npos);
    assert(s.str().find("Energie non fournie : 10 MWh") != std::string::npos);
    assert(s.str().find("Part renouvelable : 75 %") != std::string::npos);
    assert(s.str().find("Heures avec surcharge : 2") != std::string::npos);

    r.ecrireCSV("rapport.csv");
    std::ifstream f("rapport.csv");
    std::string ligne;
    int n = 0;
    while (std::getline(f, ligne)) ++n;
    assert(n == 3); // en-tête + 2 heures

    r.afficherResume();
    r.reset();
    std::ostringstream vide;
    r.afficherResume(vide);
    assert(vide.str().find("Part renouvelable : 0 %") != std::string::npos);

    std::cout << "Report : OK\n";
}