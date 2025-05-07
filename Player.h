#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

class Player
{
private:
    sf::Sprite sprite;
    sf::Texture texture;
public:
    Player();
    void move(float offsetX, float offsetY);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getGlobalBounds() const;
    void setPosition(float x, float y);
    void setRotation(float angle);
    void setScale(float x, float y);
    sf::Vector2f getPosition() const;
};

#endif

