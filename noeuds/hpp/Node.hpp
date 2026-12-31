#pragma once

#include <string>

namespace pg
{
    class Node
    {
    protected:
        std::string nom;

    public:
        Node(std::string n);
        std::string getNom() const;
        virtual ~Node() = default;
        virtual double injectionNette() const { return 0; }
    };

}
