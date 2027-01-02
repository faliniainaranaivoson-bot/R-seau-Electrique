#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Producteur.hpp"

namespace pg
{
    class Scenario;

    class NonPilotable : public Producteur
    {
    protected:
        Power p_disponible;
        Power p_ecr;
        // constructeur reservé aux classes filles
        NonPilotable(const std::string &n, Power max);

    public:
        bool pilotable() const override;
        Power p_disp(int t, const Scenario &sc) const override = 0;
        void calculerDisponible(int t, const Scenario &sc);
        void ecreter(Power cible);
        void reset();
        Power getPdisp() const;
        Power getPecr() const;
        virtual ~NonPilotable() = default;
    };
}
