#pragma once

#include <string>

#include "commun/hpp/DynamicArray.hpp"

namespace pg
{
    struct ligne_csv {};

    class Report
    {
    private:
        // TODO: à préciser - nom de l'attribut absent de l'UML
        DynamicArray<ligne_csv> lignes;

    public:
        // TODO: à préciser - paramètres suivants (l'UML indique enregistrer(int t,…))
        void enregistrer(int t);
        void ecrireCSV(std::string chemin);
        void afficherResume();
    };
}
