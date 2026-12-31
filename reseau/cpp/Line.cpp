#include "reseau/hpp/Line.hpp"
#include <stdexcept>
#include <cmath>

namespace pg
{
    Line::Line(const std::string &nom, Node *n1, Node *n2, Power capacite){

        if(n1 == nullptr ||n2 == nullptr){
            throw std::invalid_argument("Ligne" + nom + ":noeud inconnu");
        }
        if(capacite.getValue() <=0){
            throw std::invalid_argument("Ligne" + nom + ":noeud inconnu");
        }
        this->nom = nom;
        this->n1 = n1;
        this->n2 = n2;
        this->capacite = capacite;
    }

    void Line::setFlux(double somme){
        flux = Power(std::abs(somme));
    }

    std::string Line::getNom() const{
        return nom;
    }

    Node* Line::getN1() const{
        return n1;
    }

    Node* Line::getN2() const{
        return n2;
    }

    Power Line::getCapacite() const{
        return capacite;
    }

    Power Line::getFlux() const{
        return flux;
    }

    double Line::tauCharge() const{
        return flux.getValue() / capacite.getValue();
    }

    bool Line::surchargee() const{
        return tauCharge() > 1.0;
    }

}
