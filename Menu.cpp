#include "Menu.h"
#include <iostream>
#include <cmath>

Menu::Menu(float width, float height)
    : selectedOptionIndex(0),
    animationOffset(0)
{
    // Charger la police
    if (!font.loadFromFile("ComicRelief-Regular.ttf"))
    {
        std::cerr << "Erreur : Impossible de charger la police." << std::endl;
    }

    // Charger une texture pour le fond
    if (!backgroundTexture.loadFromFile("Fenetre/ArrierePlan.jpg"))
    {
        std::cerr << "Erreur : Impossible de charger l'image de fond." << std::endl;
    }

    // Centrer le fond
    sf::Vector2u textureSize = backgroundTexture.getSize();
    sf::Vector2u windowSize(width,height);
    background.setTexture(backgroundTexture);


    float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
    float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
    background.setScale(scaleX, scaleY);
    background.setPosition(0, 0);



    background.setTexture(backgroundTexture);
	background.setPosition(0, 0);


    titleText.setFont(font);
    titleText.setString("Course_a_Velo");
    titleText.setCharacterSize(100);
    titleText.setFillColor(sf::Color::Black);
    titleText.setPosition( width / 2 - titleText.getGlobalBounds().width / 2, height * 0.1f);

    // Initialiser les options du menu
    std::vector<std::string> options = { "Jouer", "A propos", "Quitter" };

    for (size_t i = 0; i < options.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(options[i]);
        text.setCharacterSize(40);
        text.setFillColor(i == 0 ? sf::Color::Red : sf::Color::Black);
        text.setPosition(width / 2 - text.getGlobalBounds().width / 2, height * 0.7f + i * 60);
        menuOptions.push_back(text);
    }
}

Menu::~Menu()
{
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
            option.setPosition(
                option.getPosition().x + 5 * sin(animationOffset * 2),
                option.getPosition().y
            );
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
    if (selectedOptionIndex < menuOptions.size() - 1)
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

void Menu::update(sf::Time deltaTime)
{
    animationOffset += deltaTime.asSeconds();
}

void Menu::setPosition(float x, float y)
{
    // Déplacer tous les éléments du menu
    sf::Vector2f offset(
        x - background.getPosition().x,
        y - background.getPosition().y
    );

    background.move(offset);
    titleText.move(offset);

    for (auto& option : menuOptions)
    {
        option.move(offset);
    }
}