#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Producteur.hpp"

namespace pg
{
    class Pilotable : public Producteur
    {
    protected:
        Power rampe;        // vitesse max de variation
        double cout;        // coût
        double emis;        // facteur d'émission
        Power p_initial;    // puissance au pas -1, c'est avant la simulation
        Power p_precedente; // puissance au pas t-1, pour la rampe
        // constructeur reservé aux classes filles
        Pilotable(const std::string &n, Power max, Power p_initial, Power rampe, double cout, double emission);

    public:
        bool pilotable() const override;
        Power p_disp(int t, const Scenario &sc) const override;
        void setConsigne(Power cible);
        double coutInstant(Duration dt) const;
        double emissionInstant(Duration dt) const;
        double getCout() const; // getters à supprimer si pas utiles dans la simulation finale
        double getEmis() const;
        void avancer();
        void reset();
        virtual ~Pilotable() = default;
    };
}
