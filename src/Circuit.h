#pragma once
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <array>
#include <string>
#include <vector>

// Un rectangle s'écrit {x, y, largeur, hauteur}. Le terrain mesure 800 x 600.
struct Circuit {
    std::string nom;
    sf::Color couleur;
    bool avecBalles;
    sf::FloatRect arrivee;
    std::vector<sf::FloatRect> murs;
    std::vector<sf::Vector2f> trajet;   // sommets de la ligne en pointillés
};

std::array<Circuit, 4> creerCircuits();
