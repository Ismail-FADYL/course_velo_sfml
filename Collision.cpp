//#include "Collision.h"
//
//Collision::Collision(float x, float y, float width, float height)
//    : oscillation(0)
//{
//    shape.setSize(sf::Vector2f(width, height));
//    shape.setFillColor(sf::Color::Red);
//    shape.setPosition(x, y);
//    shape.setOutlineThickness(2);
//    shape.setOutlineColor(sf::Color::White);
//}
//
//Collision::~Collision()
//{
//}
//
//void Collision::draw(sf::RenderWindow& window)const
//{
//    window.draw(shape);
//}
//
//sf::FloatRect Collision::getBounds() const
//{
//    return shape.getGlobalBounds();
//}
//
//void Collision::update(sf::Time deltaTime)
//{
//    oscillation += deltaTime.asSeconds();
//    float scale = 0.9f + 0.1f * sin(oscillation * 3);
//    shape.setScale(scale, scale);
//}