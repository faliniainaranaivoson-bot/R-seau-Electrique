// Démonstration : valeurs inventées, en attendant la lecture de reseau.txt
#include <optional>
#include <memory>

#include "interface/hpp/Vue.hpp"
#include "noeuds/hpp/Batterie.hpp"
#include "noeuds/hpp/Jonction.hpp"
#include <string>

struct Faux : pg::Node {
    double p;
    Faux(const std::string &nom, double p) : pg::Node(nom), p(p) {}
    double injectionNette() const override { return p; }
};

int main() {
    pg::Grid g;
    g.addNode(std::make_unique<pg::Jonction>("J0"));
    g.addNode(std::make_unique<Faux>("G1", 10));
    g.addNode(std::make_unique<Faux>("C1", 5));
    g.addNode(std::make_unique<pg::Jonction>("J1"));
    g.addNode(std::make_unique<Faux>("S1", 40));
    g.addNode(std::make_unique<Faux>("W1", 20));
    g.addNode(std::make_unique<pg::Batterie>("B1", pg::Power(25), pg::Energy(100), pg::Energy(50)));
    g.addNode(std::make_unique<pg::Jonction>("J2"));
    g.addNode(std::make_unique<Faux>("H1", -35));
    g.addNode(std::make_unique<Faux>("F1", -30));
    g.addNode(std::make_unique<Faux>("HO1", -8));

    g.addLine("L1", "J0", "G1", pg::Power(80));
    g.addLine("L2", "J0", "J1", pg::Power(50));
    g.addLine("L3", "J1", "S1", pg::Power(60));
    g.addLine("L4", "J1", "W1", pg::Power(50));
    g.addLine("L5", "J1", "B1", pg::Power(30));
    g.addLine("L6", "J0", "J2", pg::Power(80));
    g.addLine("L7", "J2", "H1", pg::Power(50));
    g.addLine("L8", "J2", "F1", pg::Power(40));
    g.addLine("L9", "J2", "HO1", pg::Power(10));
    g.addLine("L10", "J0", "C1", pg::Power(40));
    g.calculerFlux();

    pg::Vue vue(g);
    sf::RenderWindow fenetre(sf::VideoMode({1000u, 700u}), "Reseau electrique");
    fenetre.setFramerateLimit(60);

    int t = 0; 
    bool pause = false;
    float delai = 0.5f; 
    sf::Clock horloge;

    while (fenetre.isOpen()) {
        while (const std::optional event = fenetre.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                fenetre.close();

            if (const auto *touche = event->getIf<sf::Event::KeyPressed>()) {
                if (touche->code == sf::Keyboard::Key::Space)
                    pause = !pause;
                if (touche->code == sf::Keyboard::Key::Up && delai > 0.05f)
                    delai /= 2.f; // plus vite
                if (touche->code == sf::Keyboard::Key::Down && delai < 4.f)
                    delai *= 2.f; // moins vite
                if (touche->code == sf::Keyboard::Key::R)
                    t = 0; // relancer
            }
             if (const auto *souris = event->getIf<sf::Event::MouseButtonPressed>())
                    vue.selectionner(fenetre.mapPixelToCoords(souris->position));
        }

        if (!pause && t < 167 && horloge.getElapsedTime().asSeconds() >= delai) {
            ++t;
            horloge.restart();
        }
        fenetre.setTitle("Jour " + std::to_string(t / 24 + 1) + ", " +
                         std::to_string(t % 24) + " h" + (pause ? " (pause)" : ""));

        fenetre.clear(sf::Color::Black);
        vue.dessiner(fenetre);
        fenetre.display();
    }
}