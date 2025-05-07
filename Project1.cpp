#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "About.h"
#include "Style.h"

int main()
{
    sf::Font font;
    try
    {
        font.loadFromFile("ComicRelief-Regular.ttf");
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
        return -1;
    }


	int selectedStyle = 1;
    const float windowWidth = 800.0f;
    const float windowHeight = 600.0f;
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Jeu de course");
    window.setFramerateLimit(60);
    Menu menu(windowWidth, windowHeight,font);
    About about(windowWidth, windowHeight,font);
    Style styleMenu(windowWidth, windowHeight,font);

    std::vector<std::string> options = { "MENU","STYLE", "PLAY", "ABOUT", "EXIT"};
     std::string currentState = "MENU";

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (currentState == "MENU")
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
                            currentState = "PLAY";
                        }
                        else if (selectedOption == 1) // Style
                        {
                            currentState = "STYLE";
                        }

                        else if (selectedOption == 2) // À propos
                        {
                            currentState = "ABOUT";
                        }
                        else if (selectedOption == 3) // Quitter
                        {
                            currentState = "EXIT";
                        }
                    }
                }
            }
            else if (currentState == "ABOUT")
            {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                {
                    currentState = "MENU";
                }
            }
        }

        // Gestion des états
        if (currentState == "MENU")
        {
            menu.draw(window);
            window.display();
        }

        //Le style de jeux
        else if (currentState == "STYLE")
        {
            
            int style = styleMenu.display(window);
            if (style == -1) {
                currentState = "MENU";
            }
            else {
                selectedStyle = style;
                std::cout << "Style selectionne : " << selectedStyle << std::endl;
                currentState = "MENU";
            }
        }
        else if (currentState == "PLAY")
        {
            Game game(selectedStyle);
            game.run(); // La méthode run() gère son propre rendu
            currentState = "MENU";
        }
        else if (currentState == "ABOUT")
        {
            window.clear(sf::Color::Black); // Fond noir pour la section "À propos"
            about.draw(window);
            window.display();
        }
        else if (currentState == "EXIT")
        {
            window.close();
        } 
    }
    return 0;
}
