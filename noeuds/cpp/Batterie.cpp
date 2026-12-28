#include "noeuds/hpp/Batterie.hpp"
#include <iostream>
#include <algorithm>
namespace pg
{
    Batterie::Batterie(const std::string &nom, Power pmax, Energy emax, Energy e_init)
        : Node(nom), pmax(pmax), emax(emax), e_courant(e_init)
    {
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
    void Batterie::avancerPas(Duration dt)
    {
        e_courant = Energy(e_courant.getValue() + (n * p_ch.getValue() * dt.getValue() - p_dis.getValue() * dt.getValue() / n));
    }
}
