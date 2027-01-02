#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Consommateur : public Node
    {
    protected:
        Power base;             // puissance de base, sert à calculer la demande
        int priorite;           // 1 = le plus important, délesté en dernier
        Power demande_courante; // demande du pas courant
        Power delestage;        // puissance délestée au pas courant
        // constructeur reservé aux classes filles
        Consommateur(const std::string &n, Power b, int priorite);

    public:
        virtual Power demande(int t) const = 0;
        void calculerDemande(int t);
        void setDelestage(Power p);
        void reset();
        Power demandeServie() const;
        Power getDemande() const;
        Power getDelestage() const;
        int getPriorite() const;
        double injectionNette() const override; // négative : prend au réseau
        virtual ~Consommateur() = default;
    };
}
