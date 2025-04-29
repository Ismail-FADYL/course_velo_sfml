#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

class Player
{
public:
    // Constructeur et destructeur
    Player();
    ~Player();

    // Méthodes principales
    void setPosition(float x, float y); // Définir la position du joueur
    sf::Vector2f getPosition() const;  // Obtenir la position actuelle du joueur

    void move(float offsetX, float offsetY); // Déplacer le joueur
    void draw(sf::RenderWindow& window);    // Dessiner le joueur dans la fenêtre

    // Méthode pour obtenir les limites du joueur (pour les collisions)
    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite;   // Sprite pour représenter le joueur
    sf::Texture texture; // Texture associée au sprite
};

#endif

