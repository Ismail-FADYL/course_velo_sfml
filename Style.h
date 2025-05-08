#ifndef STYLE_H
#define STYLE_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Style
{
private:
    sf::Font &font;
    sf::Text titleText;
    std::vector<sf::Text> options;
    int selectedOptionIndex;
public:
    Style(float width, float height, sf::Font& font);
    void moveUp();
    void moveDown();
    int display(sf::RenderWindow& window);

};

#endif
