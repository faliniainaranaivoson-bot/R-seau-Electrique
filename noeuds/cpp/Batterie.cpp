#include "noeuds/hpp/Batterie.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace pg
{
    // cas rencontré pendant les tests(d'où le rajout de la condition)
    // l'energie initialement stocké pouvait être supérieur à l'energie max qu'on peut stocké
    Batterie::Batterie(const std::string &nom, Power pmax, Energy emax, Energy e_init)
        : Node(nom), pmax(pmax), emax(emax), e_initial(e_init), e_courant(e_init)
    {
        if (e_init > emax)
        {
            throw std::invalid_argument(nom + " : l'energie initiale ne doit pas depasser la capacite max");
        }
    }

    // double v = std::min(demander.getValue(), pmax.getValue());
    // double place = (emax.getValue() - e_courant.getValue()) / (n * dt.getValue());
    // double v = std::min(std::min(demander.getValue(), pmax.getValue()), ((emax.getValue() - e_courant.getValue()) / (n * dt.getValue())));
    void Batterie::setCharge(Power demander, Duration dt)
    {
        p_dis = Power(0);
        p_ch = Power(std::max(0.0, std::min(std::min(demander.getValue(), pmax.getValue()), ((emax.getValue() - e_courant.getValue()) / (n * dt.getValue())))));
    }

    // double v = std::min(demander.getValue(), e_courant.getValue());
    // double place = n * e_courant.getValue() / dt.getValue();
    // double v = std::min(std::min(demander.getValue(), pmax.getValue()), (n * e_courant.getValue() / dt.getValue()));
    void Batterie::setDecharge(Power demander, Duration dt)
    {
        p_ch = Power(0);
        p_dis = Power(std::max(0.0, std::min(std::min(demander.getValue(), pmax.getValue()), (n * e_courant.getValue() / dt.getValue()))));
    }

    // double delta = n * p_ch.getValue() * dt.getValue() - p_dis.getValue() * dt.getValue() / n;
    // depassement si on fait plusieurs pas de temps sur les codes commentés
    // e_courant = Energy(e_courant.getValue() + (n * p_ch.getValue() * dt.getValue() - p_dis.getValue() * dt.getValue() / n));
    // e_courant = (e_courant.getValue() > emax.getValue()) ? emax : Energy(e_courant.getValue() + (n * p_ch.getValue() * dt.getValue() - p_dis.getValue() * dt.getValue() / n));

    // corrigé
    // on fait une comparaison entre le stock et le max et on prends le minimum après
    void Batterie::avancerPas(Duration dt)
    {
        e_courant = Energy(std::max(0.0, std::min((e_courant.getValue() + (n * p_ch.getValue() * dt.getValue() - p_dis.getValue() * dt.getValue() / n)), emax.getValue())));
    }

    void Batterie::reset()
    {
        e_courant = e_initial;
        p_ch = Power(0.0);
        p_dis = Power(0.0);
    }
}
