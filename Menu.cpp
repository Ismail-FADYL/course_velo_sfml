#include "Menu.h"
#include <iostream>
#include <cmath>

Menu::Menu(float width, float height): selectedOptionIndex(0)
{
    // Charger la police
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
        backgroundTexture.loadFromFile("Fenetre/ArrierePlan.jpg");
    }
    catch (const std::exception& e)
    {
		std::cerr << "Erreur de chargement de l'image de fond : " << e.what() << std::endl;
    }
 

    // Centrer le fond
	sf::Vector2u textureSize = backgroundTexture.getSize();  //pour obtenir la taille de l'image
	sf::Vector2u windowSize(width, height);   //pour obtenir la taille de la fenetre
	background.setTexture(backgroundTexture);  //pour appliquer l'image de fond
    float scaleX =float(windowSize.x) / textureSize.x;  
    float scaleY =float(windowSize.y) / textureSize.y;
	background.setScale(scaleX, scaleY);  //pour redimensionner l'image de fond
   


    titleText.setFont(font);
    titleText.setString("Course_a_Velo");
    titleText.setCharacterSize(100);
    titleText.setFillColor(sf::Color::Black);
	titleText.setPosition(width / 2 - titleText.getGlobalBounds().width / 2, height * 0.1);  //pour centrer les trois menu

    // Initialiser les options du menu
    std::vector<std::string> options = { "Jouer","Style", "A propos", "Quitter" };
    int i;
    for ( i = 0; i < options.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(options[i]);
        text.setCharacterSize(30);
        text.setFillColor(i == 0 ? sf::Color::Red : sf::Color::Black);
        text.setPosition(width / 2 - text.getGlobalBounds().width / 2, height * 0.7f + i * 45);
        menuOptions.push_back(text);
    }
}


void Menu::draw(sf::RenderWindow& window)
{
    window.draw(background);
    window.draw(titleText);

    for (auto& option : menuOptions)
    {
        // Appliquer un effet d'animation aux options sélectionnées
        if (&option == &menuOptions[selectedOptionIndex])
        {
            option.setPosition(option.getPosition().x ,option.getPosition().y);
        }
        window.draw(option);
    }
}

void Menu::moveUp()
{
    if (selectedOptionIndex > 0)
    {
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Black);
        selectedOptionIndex--;
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown()
{
    if (selectedOptionIndex < 3)
    {
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Black);
        selectedOptionIndex++;
        menuOptions[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

int Menu::getSelectedOption() const
{
    return selectedOptionIndex;
}

