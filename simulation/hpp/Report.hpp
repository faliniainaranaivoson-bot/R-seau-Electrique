#pragma once

#include <string>
#include <iostream>
#include "commun/hpp/DynamicArray.hpp"
#include "commun/hpp/Quantity.hpp"

namespace pg
{
    struct ligne_csv{
        int t = 0;
        Power solaire, eolien, gaz, charbon; // production injectée par type
        Power demande, servie, delestee;
        Power ecretee;
        Energy stock; // total stocké dans les batteries
        Power excedent; // puissance dissipée
        double cout = 0; // euros
        double co2 = 0; // tonnes
        int surchargees = 0; // nombre de lignes surchargées
    };

    class Report
    {
    private:
        DynamicArray<ligne_csv> lignes;

    public:
        void enregistrer(int t, ligne_csv ligne);
        void ecrireCSV(const std::string &chemin) const;
        void afficherResume(std::ostream &os = std::cout) const;
        void reset();
    };
}
