#include "Game.h"
#include "Style.h"
#include <iostream>
#include <cstdlib>

Game::Game(int style) : window(sf::VideoMode(800, 600), "Jeu de course à vélo"), rectTime(0), style(style)
{
    window.setFramerateLimit(60);

    try
    {
        font.loadFromFile("ComicRelief-Bold.ttf"); // Remplacez par le chemin de votre police
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
    }
    // La couleur de fond de la fenêtre
    background.setSize(sf::Vector2f(800, 600));
    /*background.setFillColor(sf::Color::Cyan);*/

}


Game::~Game()
{    
       rectangles.erase(rectangles.begin(), rectangles.end());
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


    sf::RectangleShape rectangle;
    rectangle.setSize(sf::Vector2f(50, 50));
    rectangle.setFillColor(sf::Color::Green);

    rectangles.push_back(rectangle);
    // Initialisation des rectangles
    if (rectTime < 5)
        rectTime++;
   
    
    switch (style)
    {
    case 1:
        if (rectTime >= 5)
        {
            rectangle.setPosition(0, rand() % (window.getSize().y - 50));
            rectangles.push_back(sf::RectangleShape(rectangle));
            rectTime = 0; 
        }
        for (auto& rectangle : rectangles)
        {
            rectangle.move(5, 0); 
        }
        background.setFillColor(sf::Color::Blue);
        break;

    case 2:
        if (rectTime >= 5)
        {
            rectangle.setPosition(window.getSize().x, rand() % (window.getSize().y - 50));
            rectangles.push_back(sf::RectangleShape(rectangle));
            rectTime = 0;
        }
        for (auto& rectangle : rectangles)
        {
            rectangle.move(-5, 0);
        }
        background.setFillColor(sf::Color::Magenta);
        break;

    case 3:
        if (rectTime >= 5)
        {
            rectangle.setPosition(rand() % (window.getSize().x - 50), 0);
            rectangles.push_back(sf::RectangleShape(rectangle));
            rectTime = 0;
        }
        for (auto& rectangle : rectangles)
        {
            rectangle.move(0, 5);
        }
        background.setFillColor(sf::Color::Red);
        break;

    case 4:
        if (rectTime >= 5)
        {
            rectangle.setPosition(rand() % (window.getSize().x - 50), window.getSize().y);
            rectangles.push_back(sf::RectangleShape(rectangle));
            rectTime = 0;
        }
        for (auto& rectangle : rectangles)
        {
            rectangle.move(0, -5);
        }
        background.setFillColor(sf::Color::White);
        break;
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
    window.draw(background); // Dessine l'arrière-plan
    player.draw(window); 
	for (const auto& rectangle : rectangles) // Dessine tous les murs
	{
		window.draw(rectangle);
	} 
	

    window.display();
}

















































// Mettre à jour le temps
   //remainingTime = timeLimit - gameClock.getElapsedTime();

   //// Vérifier défaite (temps écoulé)
   //if (remainingTime <= sf::Time::Zero) {
   //    isGameOver = true;
   //    return;
   //}

   // Déplacer le joueur (exemple avec touches ZQSD)
   //float playerSpeed = 200.f * deltaTime.asSeconds();
   //if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
   //    player.move(playerSpeed, 0);
   //    remainingDistance -= playerSpeed; // Décrémenter distance
   //}
   // ... (autres mouvements)

   // Vérifier victoire (distance parcourue)
   //if (remainingDistance <= 0) {
   //    isGameOver = true;
   //    // ... (gérer victoire)
   //}


   //=============================================================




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

