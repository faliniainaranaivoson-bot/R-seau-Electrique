#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Batterie : public Node
    {
    private:
        Power pmax;          // Puissance max en charge et en décharge
        Energy emax;         // capacité totale en MWh
        const float n = 0.9; // rendement appliqué au deux sens
        Energy e_initial;    // énergie stockée au début de la simulation, pour reset()
        Energy e_courant;    // énérgie initialement stocké
        Power p_ch;          // puissance que le réseau donne pour charger la batterie
        Power p_dis;         // puissance que la batterie donne au réseau pour le déchargement

    public:
        Batterie(const std::string &nom, Power pmax, Energy emax, Energy e_init);
        void setCharge(Power p, Duration dt);
        void setDecharge(Power p, Duration dt);
        void avancerPas(Duration dt);
        void reset();
        Energy Etat() const { return e_courant; };
        Power getPch() const { return p_ch; };
        Power getPdis() const { return p_dis; };
        // positive en décharge, négative en charge
        double injectionNette() const override { return p_dis.getValue() - p_ch.getValue(); }
    };
}
