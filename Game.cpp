#include "Game.h"
#include <iostream>

Game::Game() : window(sf::VideoMode(800, 600), "Jeu de course à vélo") /*road(800.0f, 600.0f)*/
{
    window.setFramerateLimit(60);
    //if (!backgroundTexture.loadFromFile("Fenetre/Iage.jpg")) // Remplacez par le chemin de votre image
    //{
    //    std::cerr << "Erreur : Impossible de charger l'image d'arrière-plan." << std::endl;
    //}
    //backgroundSprite.setTexture(backgroundTexture);
    background.setSize(sf::Vector2f(800, 600));
    background.setFillColor(sf::Color::Cyan); // Couleur grise

    // Initialisation des murs (adapte les positions et tailles selon ton image)
    sf::RectangleShape wall1(sf::Vector2f(200, 50));
    wall1.setPosition(100, 100);
    wall1.setFillColor(sf::Color::Green);
    walls.push_back(wall1);

    sf::RectangleShape wall2(sf::Vector2f(50, 150));
    wall2.setPosition(350, 50);
    wall2.setFillColor(sf::Color::Green);
    walls.push_back(wall2);

    sf::RectangleShape wall3(sf::Vector2f(250, 50));
    wall3.setPosition(450, 200);
    wall3.setFillColor(sf::Color::Green);
    walls.push_back(wall3);

    sf::RectangleShape wall4(sf::Vector2f(50, 100));
    wall4.setPosition(650, 100);
    wall4.setFillColor(sf::Color::Green);
    walls.push_back(wall4);

    sf::RectangleShape wall5(sf::Vector2f(300, 50));
    wall5.setPosition(500, 350);
    wall5.setFillColor(sf::Color::Green);
    walls.push_back(wall5);

    sf::RectangleShape wall6(sf::Vector2f(50, 150));
    wall6.setPosition(400, 400);
    wall6.setFillColor(sf::Color::Green);
    walls.push_back(wall6);

    sf::RectangleShape wall7(sf::Vector2f(200, 50));
    wall7.setPosition(150, 500);
    wall7.setFillColor(sf::Color::Green);
    walls.push_back(wall7);

    // Initialisation de la zone de départ
    startArea.setSize(sf::Vector2f(150, 50));
    startArea.setPosition(0, 250);
    startArea.setFillColor(sf::Color::Green);

    // Initialisation de la zone d'arrivée
    finishArea.setSize(sf::Vector2f(100, 50));
    finishArea.setPosition(700, 500);
    finishArea.setFillColor(sf::Color::Green);
    

}


Game::~Game()
{
    // Nettoyage des ressources si nécessaire
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Time deltaTime = clock.restart();
        processEvents();
        update(deltaTime);
        render();
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }

        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                window.close();
            }
        }
    }
}

void Game::update(sf::Time deltaTime)
{

    for (auto& wall : walls) {
        // Déplacement
        wall.move(-wallSpeed * deltaTime.asSeconds(), 0);

        // Réapparition avec marge et positionnement précis
        if (wall.getPosition().x + wall.getSize().x < -5.0f) {
            wall.setPosition(window.getSize().x + wall.getSize().x, wall.getPosition().y);
        }
    }

    // Gestion des touches
    float speed = 200.0f * deltaTime.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        player.move(0.0f, -speed);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    {
        player.move(0.0f, speed);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        player.move(-speed, 0.0f);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        player.move(speed, 0.0f);
    }
}

void Game::render()
{
    window.clear();
    window.draw(background); // Dessine l'arrière-plan
    window.draw(startArea); // Dessine la zone de départ
    window.draw(finishArea); // Dessine la zone d'arrivée
    for (const auto& wall : walls) // Dessine tous les murs
    {
        window.draw(wall);
    }
    player.draw(window);
    window.display();
}


//==============================================================
//void Game::render()
//{
//    window.clear(sf::Color::White); // Fond blanc
//
//    // Dessiner la route
//    sf::RectangleShape road(sf::Vector2f(600, 400));
//    road.setFillColor(sf::Color(200, 200, 200)); // Gris clair
//    road.setPosition(100, 100);
//    window.draw(road);
//
//    // Dessiner les bordures
//    sf::RectangleShape border1(sf::Vector2f(600, 10)); // Bordure supérieure
//    border1.setFillColor(sf::Color::Black);
//    border1.setPosition(100, 100);
//    window.draw(border1);
//
//    sf::RectangleShape border2(sf::Vector2f(10, 400)); // Bordure gauche
//    border2.setFillColor(sf::Color::Black);
//    border2.setPosition(100, 100);
//    window.draw(border2);
//
//    sf::RectangleShape border3(sf::Vector2f(600, 10)); // Bordure inférieure
//    border3.setFillColor(sf::Color::Black);
//    border3.setPosition(100, 490);
//    window.draw(border3);
//
//    sf::RectangleShape border4(sf::Vector2f(10, 400)); // Bordure droite
//    border4.setFillColor(sf::Color::Black);
//    border4.setPosition(690, 100);
//    window.draw(border4);
//
//    // Dessiner le chemin intérieur
//    sf::RectangleShape innerPath(sf::Vector2f(400, 200));
//    innerPath.setFillColor(sf::Color::White); // Fond blanc pour le chemin
//    innerPath.setPosition(200, 200);
//    window.draw(innerPath);
//
//    // Dessiner les points de départ et d'arrivée
//    sf::Text startText, endText;
//    sf::Font font;
//    if (!font.loadFromFile("ComicRelief-Regular.ttf")) // Remplacez par le chemin de votre police
//    {
//        std::cerr << "Erreur : Impossible de charger la police." << std::endl;
//    }
//
//    startText.setFont(font);
//    startText.setString("Debut");
//    startText.setCharacterSize(30);
//    startText.setFillColor(sf::Color::Black);
//    startText.setPosition(120, 120); // Position du texte "Début"
//    window.draw(startText);
//
//    endText.setFont(font);
//    endText.setString("Fin");
//    endText.setCharacterSize(30);
//    endText.setFillColor(sf::Color::Black);
//    endText.setPosition(650, 500); // Position du texte "Fin"
//    window.draw(endText);
//
//    window.display();
//}












//void Game::handleInput(sf::Keyboard::Key key, bool isPressed)
//{
//    // Gérer les entrées clavier
//    if (isPressed)
//    {
//        if (key == sf::Keyboard::Up)
//        {
//            player.move(0.0f, -10.0f); // Déplacement vers le haut
//        }
//        else if (key == sf::Keyboard::Down)
//        {
//            player.move(0.0f, 10.0f); // Déplacement vers le bas
//        }
//        else if (key == sf::Keyboard::Left)
//        {
//            player.move(-10.0f, 0.0f); // Déplacement vers la gauche
//        }
//        else if (key == sf::Keyboard::Right)
//        {
//            player.move(10.0f, 0.0f); // Déplacement vers la droite
//        }
//    }
//}
//
//void Game::handleMouseClick(int x, int y)
//{
//	// Gérer les clics de souris
//	std::cout << "Clic de souris à la position : (" << x << ", " << y << ")" << std::endl;
//}
//
//void Game::handleMouseMove(int x, int y)
//{
//	// Gérer le mouvement de la souris
//	std::cout << "Mouvement de souris à la position : (" << x << ", " << y << ")" << std::endl;
//}
//
//void Game::handleMouseRelease(int x, int y)
//{
//	// Gérer le relâchement de la souris
//	std::cout << "Relâchement de souris à la position : (" << x << ", " << y << ")" << std::endl;
//}
//
//void Game::handleMouseWheelScroll(int delta)
//{
//	// Gérer le défilement de la molette de la souris
//	std::cout << "Défilement de la molette de la souris : " << delta << std::endl;
//}
//
//void Game::handleTextEntered(sf::Event::TextEvent textEvent)
//{
//	// Gérer la saisie de texte
//	std::cout << "Saisie de texte : " << static_cast<char>(textEvent.unicode) << std::endl;
//}
//
//void Game::handleJoystickButtonPressed(unsigned int buttonIndex)
//{
//	// Gérer les boutons de la manette
//	std::cout << "Bouton de manette pressé : " << buttonIndex << std::endl;
//}
//
//void Game::handleJoystickButtonReleased(unsigned int buttonIndex)
//{
//    // Gérer les boutons de la manette
//    std::cout << "Bouton de manette pressé : " << buttonIndex << std::endl;
//}
//void Game::handleJoystickMoved(unsigned int axis, float position)
//{
//	// Gérer le mouvement du joystick
//	std::cout << "Joystick déplacé sur l'axe " << axis << " à la position " << position << std::endl;
//}
//

