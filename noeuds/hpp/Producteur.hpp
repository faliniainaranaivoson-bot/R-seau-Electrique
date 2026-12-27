#pragma once

#include "commun/hpp/Quantity.hpp"
#include "noeuds/hpp/Node.hpp"

class Scenario;

class Producteur : public Node {
protected:
    Power pmax;
    Power P_inj;

public:
    // TODO: à préciser - types de t et sc (l'UML indique p_disp(t,sc))
    virtual Power p_disp(int t, Scenario& sc) = 0;
    virtual bool pilotable() = 0;
    virtual ~Producteur() = default;
};
