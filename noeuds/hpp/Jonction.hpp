#pragma once

#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Jonction : public Node
    {
    public:
        Jonction(const std::string &nom) : Node(nom) {}
    };
}
