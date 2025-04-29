#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "About.h"

int main()
{
    // Dimensions de la fenêtre
    const float windowWidth = 800.0f;
    const float windowHeight = 600.0f;

    // Création de la fenêtre SFML
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Jeu de course A velo");
    window.setFramerateLimit(60);

    // Initialisation du menu principal
    Menu menu(windowWidth, windowHeight);

    // Initialisation de la section "À propos"
    About about(windowWidth, windowHeight);

    // État du jeu
    enum GameState { MENU, PLAY, ABOUT, EXIT };
    GameState currentState = MENU;

    // Boucle principale
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (currentState == MENU)
            {
                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::Up)
                    {
                        menu.moveUp();
                    }
                    else if (event.key.code == sf::Keyboard::Down)
                    {
                        menu.moveDown();
                    }
                    else if (event.key.code == sf::Keyboard::Enter)
                    {
                        int selectedOption = menu.getSelectedOption();
                        if (selectedOption == 0) // Jouer
                        {
                            currentState = PLAY;
                        }
                        else if (selectedOption == 1) // À propos
                        {
                            currentState = ABOUT;
                        }
                        else if (selectedOption == 2) // Quitter
                        {
                            currentState = EXIT;
                        }
                    }
                }
            }
            else if (currentState == ABOUT)
            {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                {
                    currentState = MENU;
                }
            }
        }

        // Gestion des états
        if (currentState == MENU)
        {
            //window.clear(sf::Color::Black); // Fond noir pour le menu
            menu.draw(window);
            window.display();
        }
        else if (currentState == PLAY)
        {
            Game game;
            game.run(); // La méthode run() gère son propre rendu
            currentState = MENU; // Retour au menu après la fin du jeu
        }
        else if (currentState == ABOUT)
        {
            window.clear(sf::Color::Black); // Fond noir pour la section "À propos"
            about.draw(window);
            window.display();
        }
        else if (currentState == EXIT)
        {
            window.close();
        } 
    }
    return 0;
}
