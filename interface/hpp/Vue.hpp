#pragma once

#include <SFML/Graphics.hpp>

#include "commun/hpp/DynamicArray.hpp"
#include "reseau/hpp/Grid.hpp"

namespace pg
{
    class Vue{
    private:
        Grid &grid;
        sf::Font police;
        DynamicArray<sf::Vector2f> positions; 
        int feuilles = 0; // sert à espacer les bouts de branches

        int indice(const Node *noeud) const;
        float placer(int i, const Line *venue, int profondeur);
        void dessinerLigne(sf::RenderWindow &fenetre, Line &ligne);
        void dessinerNoeud(sf::RenderWindow &fenetre, int i);
        void ecrire(sf::RenderWindow &fenetre, const std::string &texte, sf::Vector2f ou);
        int choisi = -1;   
        void dessinerDetails(sf::RenderWindow &fenetre);
    public:
        explicit Vue(Grid &grid);
        void dessiner(sf::RenderWindow &fenetre);
        void selectionner(sf::Vector2f clic);
    };
}