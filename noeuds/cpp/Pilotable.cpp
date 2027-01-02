#include "noeuds/hpp/Pilotable.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace pg
{
    Pilotable::Pilotable(const std::string &n, Power max, Power p_init, Power r, double c, double emission)
        : Producteur(n, max), rampe(r), cout(c), emis(emission), p_initial(p_init), p_precedente(p_initial)
    {
        if (c < 0 || emission < 0)
        {
            throw std::invalid_argument(n + " : cout et emission doivent etre positifs");
        }
        if (p_init > max)
        {
            throw std::invalid_argument(n + " : la puissance initiale ne doit pas depasser la puissance max");
        }
    }

    bool Pilotable::pilotable() const
    {
        return true;
    }

    double Pilotable::getCout() const { return cout; }

    double Pilotable::getEmis() const { return emis; }

    double Pilotable::coutInstant(Duration dt) const
    {
        // return cout * dt.getValue() * p_inj.getValue();
        return (p_inj * dt).getValue() * cout;
    }

    double Pilotable::emissionInstant(Duration dt) const
    {
        // return emis * dt.getValue() * p_inj.getValue();
        return (p_inj * dt).getValue() * emis;
    }

    // Puissance max atteignable à ce pas : limitée par la rampe et par pmax.
    // Ne dépend ni de l'heure ni de la météo, d'où les paramètres sans nom.
    Power Pilotable::p_disp(int, const Scenario &) const
    {
        return std::min(pmax, p_precedente + rampe);
    }

    void Pilotable::setConsigne(Power cible)
    {
        // Power bas = std::max(Power(0.0), p_precedente - rampe);
        // Power haut = std::min(pmax, p_precedente + rampe);
        if (cible < std::max(Power(0.0), p_precedente - rampe))
        {
            p_inj = std::max(Power(0.0), p_precedente - rampe);
        }
        else if (cible > std::min(pmax, p_precedente + rampe))
        {
            p_inj = std::min(pmax, p_precedente + rampe);
        }
        else
        {
            p_inj = cible;
        }
    }

    void Pilotable::avancer()
    {
        p_precedente = p_inj;
    }

    void Pilotable::reset()
    {
        p_precedente = p_initial;
        setInjection(Power(0.0));
    }
}
