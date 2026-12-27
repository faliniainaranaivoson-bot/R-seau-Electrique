#pragma once

#include <string>

// TODO: à préciser - classe <<abstract>> sans méthode virtuelle pure dans l'UML
class Node {
protected:
    std::string nom;

public:
    std::string getNom() const;
    virtual ~Node() = default;
};
