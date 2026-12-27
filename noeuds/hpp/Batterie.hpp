#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

class Batterie : public Node {
private:
    Power pmax;
    Energy Emax;
    // TODO: à préciser - type de la constante eta = 0.9 (attribut non déclaré en attendant)
    Energy E_cur;
    Power P_ch;
    Power P_dis;

public:
    // TODO: à préciser - paramètres et types de retour de setCharge et setDecharge
    void setCharge();
    void setDecharge();
    // TODO: à préciser - type de dt et type de retour
    void update(Duration dt);
    Energy etat();
};
