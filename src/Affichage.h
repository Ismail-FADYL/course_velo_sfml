#pragma once
#include "Partie.h"
#include <SFML/Graphics.hpp>

// Toutes les ressources SFML vivent aussi longtemps que cet objet.
class Affichage {
    sf::RenderWindow& fenetre;
    const std::array<Circuit, 4>& pistes;
    sf::Font titre, texte;
    sf::Texture photo;
    sf::RenderTexture plans[4], velo;
    void preparerPlan(int numero);
    void preparerVelo();
    void ecrire(const std::string& s, const sf::Font& police, unsigned taille,
                float x, float y, sf::Color couleur, bool centre = false);
    void fond();
    void bandeau(const std::string& gauche, const std::string& droite);
    void bilan(const Partie& partie, bool pause);
public:
    Affichage(sf::RenderWindow& cible, const std::array<Circuit, 4>& circuits);
    void menu(int choix, int numero);
    void circuits(int choix);
    void aide();
    void course(const Partie& partie, int numero, bool pause);
};
