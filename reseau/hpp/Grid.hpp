#pragma once

#include <string>

#include "commun/hpp/DynamicArray.hpp"

namespace pg
{
    class Line;
    class Node;

    class Grid
    {
    private:
        DynamicArray<Node*> noeuds;
        DynamicArray<Line*> lignes;
        Node* racine;

    public:
        // TODO: à préciser - types de retour de addNode, addLine et calculerFlux
        void addNode(Node* noeud);
        void addLine(Line* ligne);
        Node* trouver(std::string nom);
        DynamicArray<Node*> sousArbre(Line* ligne);
        void calculerFlux(int t);
    };
}
