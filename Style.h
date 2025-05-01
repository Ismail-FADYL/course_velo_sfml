#ifndef STYLE_H
#define STYLE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Style {
public:
    Style(float width, float height);
    int display(sf::RenderWindow& window); 

private:
    sf::Font font;
    sf::Text titleText;
    std::vector<sf::Text> options;
    int selectedOptionIndex;

    void moveUp();
    void moveDown();
};

#endif
