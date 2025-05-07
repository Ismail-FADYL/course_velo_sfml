#include "Player.h"
#include <iostream>

Player::Player()
{
    try
    {
        texture.loadFromFile("Fenetre/Moto.png");
	}
	catch (const std::exception& e)
	{
		std::cerr << "Erreur de chargement de la texture : " << e.what() << std::endl;

	}    
    sprite.setTexture(texture);
	sprite.setScale(0.23f, 0.23f);
	sf::Vector2u textureSize = texture.getSize();
	sprite.setOrigin(textureSize.x / 2, textureSize.y / 2);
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

void Player::setRotation(float angle)
{
	sprite.setRotation(angle); // Applique la rotation au sprite
}
void Player::setScale(float x, float y)
{
	sprite.setScale(x, y); // Applique l'échelle au sprite
}
sf::Vector2f Player::getPosition() const
{
	return sprite.getPosition();
}