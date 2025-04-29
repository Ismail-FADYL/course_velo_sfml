#ifndef ABOUT_H
#define ABOUT_H

#include <SFML/Graphics.hpp>
#include <string>

class About
{
public:
    About(float width, float height);
    ~About();

    void draw(sf::RenderWindow& window);
    void setText(const std::string& text);

private:
    sf::Font font;
    sf::Text aboutText;
};

#endif

