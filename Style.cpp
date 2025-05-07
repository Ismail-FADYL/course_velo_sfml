#include "Style.h"
#include <iostream>


Style::Style(float width, float height) : selectedOptionIndex(0)
{
    try
    {
        font.loadFromFile("ComicRelief-Regular.ttf");
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
    }

    // Configurer le titre
    titleText.setFont(font);
    titleText.setString("Choisissez le style de jeu");
    titleText.setCharacterSize(35);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(width / 2 - titleText.getGlobalBounds().width / 2, 50);

    // Configurer les options
    std::string labels[] = { "Style 1", "Style 2", "Style 3","Style 4"};
    for (int i = 0; i < 4; ++i) {
        sf::Text option;
        option.setFont(font);
        option.setString(labels[i]);
        option.setCharacterSize(40);
        option.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
        option.setPosition(width / 2 - option.getGlobalBounds().width / 2, height *0.3  + i * 60);
        options.push_back(option);
    }
}


void Style::moveUp() 
{
    if (selectedOptionIndex > 0) {
        options[selectedOptionIndex].setFillColor(sf::Color::White);
        selectedOptionIndex--;
        options[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

void Style::moveDown() 
{
    if (selectedOptionIndex < options.size() - 1) {
        options[selectedOptionIndex].setFillColor(sf::Color::White);
        selectedOptionIndex++;
        options[selectedOptionIndex].setFillColor(sf::Color::Red);
    }
}

int Style::display(sf::RenderWindow& window) {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return -1; 
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    moveUp();
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    moveDown();
                }
                else if (event.key.code == sf::Keyboard::Enter) {
                    return selectedOptionIndex + 1; // Retourne l'option sélectionnée
                }
            }
        }

        // Afficher le menu
        window.clear(sf::Color::Black);
        window.draw(titleText);
        for (const auto& option : options) 
        {
            window.draw(option);
        }
        window.display();
    }

    return -1;
}
