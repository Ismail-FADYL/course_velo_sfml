#include "Player.h"
#include <iostream>

Player::Player()
{
    try
    {
        texture.loadFromFile("Fenetre/Velo.png");
	}
	catch (const std::exception& e)
	{
		std::cerr << "Erreur de chargement de la texture : " << e.what() << std::endl;

	}
    
    
    sprite.setTexture(texture);
	sprite.setScale(0.3f, 0.3f);
	
}
void Player::setPosition(float x, float y)
{
	sprite.setPosition(x, y);
}


void Player::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

void Player::move(float offsetX, float offsetY)
{
    sprite.move(offsetX, offsetY);
}
sf::FloatRect Player::getGlobalBounds() const
{
	return sprite.getGlobalBounds();
}