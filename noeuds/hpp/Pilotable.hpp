#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Producteur.hpp"

namespace pg
{
    // TODO: à préciser - visibilités absentes de l'UML
    // TODO: à préciser - redéfinition de pilotable() absente de l'UML
    class Pilotable : public Producteur
    {
    protected:
        Power rho;
        Power cout; // TODO: à préciser - un coût est-il bien une Power ?
        Power emis; // TODO: à préciser - une émission est-elle bien une Power ?
        Power P0;
        Power Ppre;

    public:
        // TODO: à préciser - nom complet, paramètres et type de retour (l'UML indique setCons. (ramp OK))
        void setConsigne();
        virtual ~Pilotable() = default;
    };
}
