#include "interface/hpp/Vue.hpp"
#include "noeuds/hpp/Batterie.hpp"
#include "noeuds/hpp/Jonction.hpp"

#include <algorithm> // std::max
#include <cmath>     // std::sqrt, std::atan2
#include <sstream>
#include <stdexcept>

namespace pg
{
    Vue::Vue(Grid &grid) : grid(grid)
    {
        if (!police.openFromFile("C:/Windows/Fonts/arial.ttf") &&
            !police.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
            throw std::runtime_error("Aucune police trouvee");

        for (int i = 0; i < grid.nbNoeuds(); ++i)
            positions.push_back(sf::Vector2f(0.f, 0.f));
        placer(indice(grid.getRacine()), nullptr, 0);

        for (auto &p : positions)
            p.x = 80.f + p.x * (840.f / std::max(1, feuilles - 1));
    }

    int Vue::indice(const Node *noeud) const
    {
        for (int i = 0; i < grid.nbNoeuds(); ++i)
            if (&grid.noeud(i) == noeud)
                return i;
        throw std::runtime_error("Noeud inconnu");
    }

    float Vue::placer(int i, const Line *venue, int profondeur)
    {
        float somme = 0.f;
        int enfants = 0;
        for (int k = 0; k < grid.nbLignes(); ++k)
        {
            Line &l = grid.ligne(k);
            if (&l == venue)
                continue;
            if (l.getN1() == &grid.noeud(i))
                somme += placer(indice(l.getN2()), &l, profondeur + 1);
            else if (l.getN2() == &grid.noeud(i))
                somme += placer(indice(l.getN1()), &l, profondeur + 1);
            else
                continue;
            ++enfants;
        }

        float colonne = enfants == 0 ? static_cast<float>(feuilles++) : somme / enfants;
        positions[i] = sf::Vector2f(colonne, 120.f + 200.f * profondeur);
        return colonne;
    }

    void Vue::ecrire(sf::RenderWindow &fenetre, const std::string &texte, sf::Vector2f ou)
    {
        sf::Text t(police, texte, 14);
        t.setPosition(ou);
        fenetre.draw(t);
    }

    void Vue::dessinerLigne(sf::RenderWindow &fenetre, Line &ligne)
    {
        sf::Vector2f a = positions[indice(ligne.getN1())];
        sf::Vector2f b = positions[indice(ligne.getN2())];
        float dx = b.x - a.x, dy = b.y - a.y;

        float epaisseur = 1.f + static_cast<float>(ligne.getFlux().getValue()) / 8.f;

        sf::Color couleur = sf::Color::Green;
        if (ligne.tauCharge() > 1.0)
            couleur = sf::Color::Red;
        else if (ligne.tauCharge() >= 0.8)
            couleur = sf::Color(255, 165, 0);

        sf::RectangleShape trait({std::sqrt(dx * dx + dy * dy), epaisseur});
        trait.setOrigin({0.f, epaisseur / 2.f});
        trait.setPosition(a);
        trait.setRotation(sf::radians(std::atan2(dy, dx)));
        trait.setFillColor(couleur);
        fenetre.draw(trait);

        ecrire(fenetre, ligne.getNom(), {(a.x + b.x) / 2.f + 6.f, (a.y + b.y) / 2.f - 8.f});
    }

    void Vue::dessinerNoeud(sf::RenderWindow &fenetre, int i)
    {
        Node &n = grid.noeud(i);
        sf::Vector2f p = positions[i];

        sf::CircleShape cercle(18.f);
        cercle.setOrigin({18.f, 18.f});
        cercle.setPosition(p);

        Batterie *batterie = dynamic_cast<Batterie *>(&n);
        if (batterie != nullptr)
            cercle.setFillColor(sf::Color::Cyan);
        else if (dynamic_cast<Jonction *>(&n) != nullptr)
            cercle.setFillColor(sf::Color(150, 150, 150));
        else if (n.injectionNette() < 0)
            cercle.setFillColor(sf::Color(80, 130, 255)); // consomme
        else
            cercle.setFillColor(sf::Color::Yellow); // produit
        fenetre.draw(cercle);

        ecrire(fenetre, n.getNom(), {p.x - 14.f, p.y + 22.f});

        if (batterie != nullptr)
        {
            std::ostringstream s;
            s << batterie->Etat().getValue() << " MWh";
            ecrire(fenetre, s.str(), {p.x - 24.f, p.y + 40.f});
        }
    }

    void Vue::dessiner(sf::RenderWindow &fenetre)
    {
        for (int k = 0; k < grid.nbLignes(); ++k)
            dessinerLigne(fenetre, grid.ligne(k));
        for (int i = 0; i < grid.nbNoeuds(); ++i)
            dessinerNoeud(fenetre, i);
        dessinerDetails(fenetre); 
    }

    void Vue::selectionner(sf::Vector2f clic)
    {
        choisi = -1;
        for (int i = 0; i < grid.nbNoeuds(); ++i)
        {
            float dx = clic.x - positions[i].x;
            float dy = clic.y - positions[i].y;
            if (dx * dx + dy * dy <= 18.f * 18.f) // le clic est dans le cercle
                choisi = i;
        }
    }

    void Vue::dessinerDetails(sf::RenderWindow &fenetre)
    {
        if (choisi < 0)
            return;
        Node &n = grid.noeud(choisi);

        std::ostringstream s;
        s << "Noeud : " << n.getNom() << "\n"
          << "Puissance : " << n.injectionNette() << " MW";
        if (Batterie *b = dynamic_cast<Batterie *>(&n))
            s << "\nStock : " << b->Etat().getValue() << " MWh";
        ecrire(fenetre, s.str(), {10.f, 10.f});
    }
}