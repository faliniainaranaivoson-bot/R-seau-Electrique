#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Scenario;

    class Producteur : public Node
    {
    protected:
        Power pmax;  // capacité max de l'équipement
        Power p_inj; // puissance que l'equipement injecte au réseau

    public:
        Producteur(const std::string &n, Power p);
        virtual Power p_disp(int t, const Scenario &sc) const = 0;
        virtual bool pilotable() const = 0;
        Power p_inj_actuelle() const;
        void setInjection(Power p);
        double injectionNette() const override; // positive : fournit au réseau
        virtual ~Producteur() = default;
    };

}
