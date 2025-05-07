#ifndef ABOUT_H
#define ABOUT_H
#include <SFML/Graphics.hpp>
#include <string>

class About
{
private:
    sf::Font& font;
	sf::Text titleText;
    sf::Text aboutText;
public:
    About(float width, float height, sf::Font& font);
    void draw(sf::RenderWindow& window);

};
#endif

