#include "Menu.h"
#include <iostream>
#include <cmath>

Menu::Menu(float width, float height): selectedOptionIndex(0)
{
    try
    {
        font.loadFromFile("ComicRelief-Regular.ttf");
    }
	catch (const std::exception& e)
    {
		std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
    }
    try
    {
        backgroundTexture.loadFromFile("Fenetre/capture2.png");
    }
    catch (const std::exception& e)
    {
		std::cerr << "Erreur de chargement de l'image de fond : " << e.what() << std::endl;
    }
 
	sf::Vector2u textureSize = backgroundTexture.getSize(); 
	sf::Vector2u windowSize(width, height);
	background.setTexture(backgroundTexture);
    float scaleX =float(windowSize.x) / textureSize.x;  
    float scaleY =float(windowSize.y) / textureSize.y;
	background.setScale(scaleX, scaleY);
   
    titleText.setFont(font);
    titleText.setString("Course a Moto");
    titleText.setCharacterSize(100);
	titleText.setStyle(sf::Text::Bold);
    titleText.setFillColor(sf::Color::White);
	titleText.setPosition(width / 2 - titleText.getGlobalBounds().width / 2, height * 0.06);

    std::vector<std::string> options = { "Jouer","Styles", "A propos", "Quitter" };
    int i;
    for ( i = 0; i < options.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(options[i]);
        text.setCharacterSize(60);
        text.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
        text.setPosition(width / 4 - text.getGlobalBounds().width / 2, height * 0.3f + i * 70);
        menuOptions.push_back(text);
    }
}
void Menu::draw(sf::RenderWindow& window)
{
    window.draw(background);
    window.draw(titleText);

    for (auto& option : menuOptions)
    {
        window.draw(option);
    }
}

void Menu::moveUp()
{
    if (selectedOptionIndex > 0)
    {
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::White);
        selectedOptionIndex--;
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown()
{
    if (selectedOptionIndex < 3)
    {
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::White);
        selectedOptionIndex++;
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

int Menu::getSelectedOption() const
{
    return selectedOptionIndex;
}

