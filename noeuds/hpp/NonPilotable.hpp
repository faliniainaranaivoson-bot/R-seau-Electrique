#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Producteur.hpp"

namespace pg
{
    // TODO: à préciser - visibilités absentes de l'UML
    // TODO: à préciser - redéfinition de pilotable() absente de l'UML
    class NonPilotable : public Producteur
    {
    protected:
        Power Pdisp;
        Power Pecr;

    public:
        // TODO: à préciser - paramètres et type de retour (l'UML indique écrêter (set))
        void ecreter();
        virtual ~NonPilotable() = default;
    };
}
