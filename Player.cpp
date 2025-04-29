#include "Player.h"
#include <iostream>

Player::Player()
{
    // Charger la texture pour le joueur (vélo)
    if (!texture.loadFromFile("Fenetre/Velo.png"));
    {
        std::cerr << "Erreur : Impossible de charger la texture du joueur." << std::endl;
        //exit(EXIT_FAILURE); // Arrête le programme
    }
    sprite.setTexture(texture);
	sprite.setPosition(0, 0); // Position initiale du joueur
	sprite.setScale(0.1f, 0.1f); // Échelle pour ajuster la taille du sprite
}

Player::~Player()
{
    // Rien à nettoyer pour l'instant
}

void Player::setPosition(float x, float y)
{
    sprite.setPosition(x, y);
}

sf::Vector2f Player::getPosition() const
{
    return sprite.getPosition();
}

void Player::move(float offsetX, float offsetY)
{
    sprite.move(offsetX, offsetY);
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

sf::FloatRect Player::getBounds() const
{
    return sprite.getGlobalBounds(); // Retourne les limites globales du sprite pour les collisions
}

