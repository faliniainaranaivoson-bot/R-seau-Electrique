#pragma once

#include <string>
#include <memory>

#include "commun/hpp/DynamicArray.hpp"
#include "Line.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    class Line;
    class Node;

    class Grid
    {
    private:
        DynamicArray<std::unique_ptr<Node>> noeuds;
        DynamicArray<std::unique_ptr<Line>> lignes;
        Node* racine = nullptr;

        double parcourir(Node *noeud, const Line *venue, DynamicArray<Node *> &vus);

    public:
        void addNode(std::unique_ptr<Node> noeud);
        void addLine(const std::string &nom, const std::string &n1,
                     const std::string &n2, Power capacite);
        Node* trouver(const std::string &nom) const;
        Node* getRacine()const;

        int nbNoeuds() const;
        int nbLignes() const;
        Node &noeud(int i);
        Line &ligne(int i);
        void calculerFlux();
    };
}
