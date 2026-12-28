#include "noeuds/hpp/Node.hpp"
#include <iostream>

namespace pg
{
    Node::Node(std::string n) : nom(n) {};

    std::string Node::getNom() const
    {
        return nom;
    }
}