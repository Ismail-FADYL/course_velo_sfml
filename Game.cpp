#include "Game.h"
#include "Style.h"

#include <iostream>
#define WIDTH  800
#define HEIGHT  600

Game::Game(int style) : window(sf::VideoMode(WIDTH, HEIGHT ), "Jeu de course", sf::Style::Titlebar), style(style),rectTime(0.0f), collisionCount(0), remainingTime(sf::seconds(60)), isGameOver(0)
{
    window.setFramerateLimit(60);

    try
    {
        font.loadFromFile("ComicRelief-Bold.ttf");
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
    }
	player.setPosition(60, 60); // Position initiale du joueur
   try {
        backgroundTexture1.loadFromFile("Fenetre/style1.jpeg");
        backgroundTexture2.loadFromFile("Fenetre/style2.jpeg");
        backgroundTexture3.loadFromFile("Fenetre/style3.jpeg");
        backgroundTexture4.loadFromFile("Fenetre/Style4.png");
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur de chargement des images de fond : " << e.what() << std::endl;
    }
}

void Game::Collision()
{
       for (auto& mazeRectangle : mazeRectangles)
       {
            if (player.getGlobalBounds().intersects(mazeRectangle.getGlobalBounds()))
            {
                std::cout << "Collision avec un mur du labyrinthe ! : " << collisionCount << std::endl;
                collisionCount++;
			    player.setPosition(60, 60); 
                if (collisionCount >= 5)
                {
                    isGameOver = 1;
                    endGameClock.restart(); // Redémarrer l'horloge pour mesurer le délai
                }
			    break;
		    }
       }
       for (auto& circle : Circle)
       {
           if (player.getGlobalBounds().intersects(circle.getGlobalBounds()))
           {
               std::cout << "Collision avec un cercle ! : " << collisionCount << std::endl;
               player.setPosition(60, 60); // Réinitialiser la position du joueur
               collisionCount++;
               if (collisionCount >= 5)
               {
                   isGameOver = 1; // Marquer la fin du jeu
                   endGameClock.restart(); // Redémarrer l'horloge pour mesurer le délai
               }
               break;
           }
       }
}

Game::~Game()
{    
    mazeRectangles.erase(mazeRectangles.begin(), mazeRectangles.end());
    Circle.erase(Circle.begin(), Circle.end());
    Victoire.erase(Victoire.begin(), Victoire.end());
}




void Game::processEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            window.close();
        }
    }
}

sf::RectangleShape Game::createRectangle(float x, float y, float width, float height, const sf::Color& color)
{  
   sf::RectangleShape rectangle;  
   rectangle.setSize(sf::Vector2f(width, height));  
   rectangle.setFillColor(color);  
   rectangle.setPosition(x, y);  
   return rectangle;  
}


void Game::generateCircles(float x, float y, float moveSpeedY,float deplacement, sf::Time deltaTime)
{
    // Créer un cercle toutes les 0.6 secondes
    rectTime += deltaTime.asSeconds();
    if (rectTime >= 1.0f) 
    {
        sf::CircleShape circle;
        circle.setRadius(10);
        circle.setFillColor(sf::Color::Black);
        circle.setPosition(x, y);
        Circle.push_back(circle);
        rectTime = 0.0f; // Réinitialiser le temps
    }
    // Déplacer les cercles
    for (auto& circle : Circle) 
    {
        circle.move(deplacement, moveSpeedY * deltaTime.asSeconds());
    }

    // Supprimer les cercles qui sortent de l'écran
    Circle.erase(std::remove_if(Circle.begin(), Circle.end(),
        [](const sf::CircleShape& circle) {
            return circle.getPosition().y + circle.getRadius() * 2 < 0 ;}),// Si le cercle sort par le haut
        Circle.end());
}

void Game::lesStyles()
{   
    switch (style)
    {
        case 1: // Labyrinthe 1
        {
            backgroundSprite.setTexture(backgroundTexture1);
            int i, compteur = 0;
            float positionY = 15;
            float positionX = 75;
            int nombre = 27;
            while (compteur < 5) // Répéter pour 4 colonnes
            {
                if (compteur == 1 || compteur == 2 || compteur == 3)
                {
                    positionY = 60;
				    nombre = 25;
                }
                if (compteur == 4)
                {
                    positionY = 60;
				    nombre = 27;
                }
                for (int i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionX += 150;
                positionY = 15;   
                compteur++;
            }

             compteur = 0;
             positionY = 60;
             positionX = 225;
    
            while (compteur < 2) 
            {
                for ( i = 0; i < 8 ; i++) 
                {
                    Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                    positionX += 20; 
                }
                positionX += 140;
                compteur++; 
            }


            compteur = 0;
            positionY = window.getSize().y - 55;
            positionX = 75;

            while (compteur < 2)
            {
                for (i = 0; i < 8; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX += 140;
                compteur++;
            }
		    //Le rectangle de victoire
		    Victoire.push_back(createRectangle(window.getSize().x - 185, window.getSize().y - 55, 170, 40, sf::Color::White));
        
            // Liste des positions X pour les cercles  // Appeler generateCircles pour chaque position X
            std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5};
            for (float x : positionsX) {
                generateCircles(x, window.getSize().y - 20, -100.0f, 0, sf::seconds(0.006f));
            }
            mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Green));//L Temp

            mazeRectangles.push_back(createRectangle(0, 0, 15, window.getSize().y, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(0, 0, window.getSize().x, 15, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(0, window.getSize().y - 15, window.getSize().x, 15, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 15, 0, 15, window.getSize().y, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(150, 0, 15, window.getSize().x - 300, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(300, 100, 15, window.getSize().y, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(450, 0, 15, window.getSize().x - 300, sf::Color::Green));
            mazeRectangles.push_back(createRectangle(600, 100, 15, window.getSize().y, sf::Color::Green));
            break;
        }
        case 2: // Labyrinthe 2
        {
		    backgroundSprite.setTexture(backgroundTexture2);
            int i, compteur = 0;
            float positionY = 50;
            float positionX = 15;
		    int nombre = 34;
            while (compteur < 6) 
            {
                if (compteur == 1)
                {
				    positionX = 60;
				    nombre = 32;

                }
                if ( compteur == 2 || compteur == 3 || compteur == 4)
                {
                    positionX = 60;
				    nombre = 33;
                }
                if (compteur == 5)
                {
                    positionX = 15;
				    nombre = 35;

                }
                for (i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                    positionX += 20;
                }

                positionY += 100; 
                positionX = 15; 
                compteur++;     
            }
            compteur = 0;
            positionY = 150;
            positionX = 60;

            while (compteur < 2)
            {
                for (i = 0; i < 5; i++) 
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY += 100;
                compteur++;   
            }
		    positionY = 50;
            for (i = 0; i < 5; i++)
            {
                  Routes.push_back(createRectangle(window.getSize().x - 110, positionY, 5, 10, sf::Color::White));
                  positionY += 20;
            }
            compteur = 0;
            positionY = 250;
            positionX = window.getSize().x - 90;

            while (compteur < 2)
            {
                for (i = 0; i < 5; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY += 100;   
                compteur++; 
            }

            std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5 };
            for (float x : positionsX) {
                generateCircles(x, window.getSize().y - 20, -100.0f, 0, sf::seconds(0.009f));
            }
        
            mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Blue));//le temp
            Victoire.push_back(createRectangle(15, window.getSize().y - 85, 40, 70, sf::Color::White));//Pour le rectangle de victoire

            mazeRectangles.push_back(createRectangle(0, 0, 15, window.getSize().y, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(0, 0, window.getSize().x, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(0, window.getSize().y - 15, window.getSize().x, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 15, 0, 15, window.getSize().y, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(15, 100, window.getSize().x - 200, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(150, 200, window.getSize().x - 165, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(15, 300, window.getSize().x - 150, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(150, 400, window.getSize().x - 165, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(15, 500, window.getSize().x - 150, 15, sf::Color::Blue));
            mazeRectangles.push_back(createRectangle(150, 600, window.getSize().x - 165, 15, sf::Color::Blue));
            break;
        }

        case 3: // Labyrinthe 3
        {
		    backgroundSprite.setTexture(backgroundTexture3);

		    int compteur = 0;
            float positionX = 15;
            while (compteur < 2)
            {
                for (int i = 0; i < 15; i++)
                {
                    Routes.push_back(createRectangle(positionX, 60, 10, 5, sf::Color::White));
                    positionX += 20; 
                }
                positionX = window.getSize().x / 2 + 85;
                ++compteur;
            }
        
             float positionY = 60;
             positionX = window.getSize().x / 2 - 100; 
             compteur = 0;

            while (compteur < 2) 
            {
                for (int i = 0; i < 10; i++) 
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                compteur++;
                positionX = window.getSize().x / 2 + 85;
                positionY = 60; 
            }
		    positionX = 72.5;
            compteur = 0;
            while (compteur < 2)
            {
                for (int i = 0; i < 12; i++) 
                {
                    Routes.push_back(createRectangle(positionX, 250, 10, 5, sf::Color::White));
                    positionX += 20;
                }
			    positionX = window.getSize().x / 2 + 85;
			    ++compteur;
            }
            positionY = 250;
            positionX = 72.5; 
            compteur = 0;

            while (compteur < 2)
            {
                for (int i = 0; i < 5; i++) 
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                compteur++;
                positionX = window.getSize().x - 80;
                positionY = 250;
            }
            positionX = 72.5;
            compteur = 0;
            while (compteur < 2)
            {
                for (int i = 0; i < 12; i++)
                {
                    Routes.push_back(createRectangle(positionX, 335, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX = window.getSize().x / 2 + 85;
                ++compteur;
            }
            positionY = 335;
            positionX = window.getSize().x / 2 - 100;
            compteur = 0;

            while (compteur < 2)
            {
                for (int i = 0; i < 5; i++) 
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                compteur++;
                positionX = window.getSize().x / 2 + 85;
                positionY = 335;
            }





            positionX = 72.5;
            compteur = 0;
            while (compteur < 2)
            {
                for (int i = 0; i < 12; i++)
                {
                    Routes.push_back(createRectangle(positionX, 435, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX = window.getSize().x / 2 + 85;
                ++compteur;
            }
            positionY = 435;
            positionX = 72.5;
            compteur = 0;
            while (compteur < 2)
            {
                for (int i = 0; i < 6; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                compteur++;
                positionX = window.getSize().x - 80;
                positionY = 435;
            }
		    positionX = 72.5;
            for (int i = 0; i < 33; i++)
             {
                    Routes.push_back(createRectangle(positionX, 540, 10, 5, sf::Color::White));
                    positionX += 20; 
             }        

            std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5 };
            for (float x : positionsX) {
                generateCircles(x, window.getSize().y - 20, -100.0f, 0, sf::seconds(0.009f));
            }
		

            mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Red));//le temp
		    Victoire.push_back(createRectangle(window.getSize().x - 100,15, 85, 85, sf::Color::White));		//Pour le rectangle de victoire

            mazeRectangles.push_back(createRectangle(0, 0, 15, window.getSize().y, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(0, 0, window.getSize().x, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(0, window.getSize().y - 15, window.getSize().x, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 15, 0, 15, window.getSize().y, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(0, 100, window.getSize().x / 2 - 200, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 - 200, 100, 15, window.getSize().y - 500, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2, 0, 15, window.getSize().y - 100, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(150, 285, window.getSize().x - 600, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(0, 375, window.getSize().x - 600, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(150, 470, window.getSize().x - 600, 15, sf::Color::Red));
            //Gauche
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 + 185, 100, window.getSize().x / 2 - 200, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 + 185, 100, 15, window.getSize().y - 500, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 + 50, 285, window.getSize().x - 600, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 + 200, 375, window.getSize().x - 600, 15, sf::Color::Red));
            mazeRectangles.push_back(createRectangle(window.getSize().x / 2 + 50, 470, window.getSize().x - 600, 15, sf::Color::Red));
            break;
        }

        case 4: // Labyrinthe 4
        {
		    backgroundSprite.setTexture(backgroundTexture4);

            int i, compteur = 0;
            float positionY = 15;
            while (compteur < 2)
            {     
                for (i = 0; i < 12; i++)
                {
                    Routes.push_back(createRectangle(75, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY = window.getSize().y / 2 + 15;
                ++compteur;
            }

            float positionX = 75;
            compteur = 0;
            int nombre = 14;
            while (compteur < 2)
            {
                if (compteur == 1)
                    nombre = 13;
                for (i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, window.getSize().y / 2 - 50, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX = window.getSize().x / 2 + 70;
                ++compteur;
            }
            positionX = 240;
            for (i = 0; i < 22; i++)
            {
                Routes.push_back(createRectangle(positionX, window.getSize().y / 2 -250, 10, 5, sf::Color::White));
                positionX += 20;
            }
            positionY = window.getSize().y / 2 - 250;
            positionX = 240;
            compteur = 0;
            while (compteur < 2)
            {
                for (i = 0; i < 6; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY = window.getSize().y / 2 - 250;
                positionX = window.getSize().x - 120;
                ++compteur;
            }
            positionX = 250;
            compteur = 0;
            nombre = 5;
            while (compteur < 2)
            {
                if (compteur == 1)
                    nombre = 10;
                for (i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, window.getSize().y / 2 - 145, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX = window.getSize().x / 2 + 75;
                ++compteur;
            }
            positionY = window.getSize().y / 2 - 145;
		    positionX = window.getSize().x / 2 - 50;
            compteur = 0;
            while (compteur < 2)
            {
                for (i = 0; i < 5; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY = window.getSize().y / 2 - 145;
                positionX = window.getSize().x / 2 + 65;
                ++compteur;
            }
            positionY = window.getSize().y / 2 + 60;
            positionX = 220;
            compteur = 0;
            nombre = 10;
            while (compteur <5)
            {
			    if (compteur == 4)
                {
                    nombre = 15;
                    positionY = window.getSize().y / 2 - 40;
                }
                for (i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                    positionY += 20;
                }
                positionY = window.getSize().y / 2 + 60;
                positionX += 125;
                ++compteur;

            }
            positionX = 85;
            compteur = 0;
		    nombre = 7;
            while (compteur < 3)
            {
			    if (compteur == 2)
				    nombre = 6;
                for (i = 0; i < nombre; i++)
                {
                    Routes.push_back(createRectangle(positionX, window.getSize().y - 50, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX += 120;
                ++compteur;
            }
            positionX = 225;
		    positionY = window.getSize().y / 2 + 60;
            compteur = 0;
            while (compteur < 2)
            {
                for (i = 0; i < 6; i++)
                {
                    Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                    positionX += 20;
                }
                positionX += 130;
                ++compteur;
            }

            std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5 };
            for (float x : positionsX) {
                generateCircles(x, window.getSize().y - 20, -100.0f, 0, sf::seconds(0.006f));
            }

            mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Yellow));// le temp
		    Victoire.push_back(createRectangle(15, window.getSize().y / 2 + 15, 150, 40, sf::Color::White));//Pour le rectangle de victoire

            mazeRectangles.push_back(createRectangle(0, 0, 15, window.getSize().y, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(0, 0, window.getSize().x, 15, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(0, window.getSize().y - 15, window.getSize().x, 15, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 15, 0, 15, window.getSize().y, sf::Color::Yellow));
            //Haut
            mazeRectangles.push_back(createRectangle(0, window.getSize().y / 2, window.getSize().x - 150, 15, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(150, 0, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(190, window.getSize().y / 2 - 115, 100, 15, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(400, 100, 15, window.getSize().y / 2 - 150, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(315, 100, window.getSize().x / 2 - 100, 15, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(525, window.getSize().y / 2 - 115, window.getSize().x / 2 - 100, 15, sf::Color::Yellow));
            //Bas
            mazeRectangles.push_back(createRectangle(window.getSize().x - 150, window.getSize().y / 2, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 275, window.getSize().y / 2 + 100, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 400, window.getSize().y / 2, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 525, window.getSize().y / 2 + 100, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            mazeRectangles.push_back(createRectangle(window.getSize().x - 650, window.getSize().y / 2, 15, window.getSize().y / 2 - 100, sf::Color::Yellow));
            break;
        }
    }
}


void Game::victoire()
{
    for (auto& victoire : Victoire)
    {
        if (player.getGlobalBounds().intersects(victoire.getGlobalBounds()))
        {
            std::cout << "Victoire ! " << std::endl;
            isGameOver = 3;
            endGameClock.restart();
            break; 
        }
    }
}

void Game::update(sf::Time deltaTime)
{
        if (isGameOver == 1 || isGameOver == 2 || isGameOver == 3)
         {      
                if (endGameClock.getElapsedTime().asSeconds() >= 2.5f)// Vérifie si 5 secondes se sont écoulées depuis la fin du jeu
                {
                    window.close(); // Ferme la fenêtre après le délai
                }
                return; // Ne pas continuer à mettre à jour le jeu
        }
		if (isGameOver == 0) /*Décrémenter le temps restant*/
		{
			remainingTime -= deltaTime;
            if (remainingTime <= sf::Time::Zero)
            {
                std::cout << "Temps ecoule ! Fin du jeu." << std::endl;
                isGameOver = 2; 
                endGameClock.restart(); // Démarrer le timer pour la fermeture éventuelle
            }
		}
	
        lesStyles();
        // Gestion des touches
        float speed = 200.0f * deltaTime.asSeconds();
		//sf::Vector2f pos = player.getPosition();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::L)) {
            player.move(-10.f, 0.f); // à gauche // Vers la gauche
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::M)) {
            player.move(10.f, 0.f); // à droite // Vers la droite
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        {
            player.move(0.0f, -speed);
            player.setRotation(270.0f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        {
            player.move(0.0f, speed);
            player.setRotation(90.0f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            player.move(-speed, 0.0f);
            player.setRotation(0.0f); // Pas de rotation
            player.setScale(-0.2f, 0.2f); // Inverser horizontalement
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            player.move(speed, 0.0f);
            player.setRotation(0.0f);
            player.setScale(0.2f, 0.2f);
        }
        Collision();
		victoire();
}


void Game::render()
{
	window.draw(backgroundSprite);     
    for (auto& route : Routes)
    {
        window.draw(route);
    }
    for (const auto& rectangle : Victoire)
    {
        window.draw(rectangle);
    }
    for (const auto& rectangle : mazeRectangles) 
    {
        window.draw(rectangle);
    }
    for (const auto& circle : Circle) {
        window.draw(circle);
    }

    player.draw(window);

    if (isGameOver == 0)
	{
        sf::Text timerText;
        timerText.setFont(font);
        timerText.setString(std::to_string(static_cast<int>(remainingTime.asSeconds())) + "s");
        timerText.setCharacterSize(30);
        timerText.setFillColor(sf::Color::White);
        timerText.setPosition(window.getSize().x - 65, 15);
        window.draw(timerText);
	}
    if (isGameOver == 1)
    {
        sf::Text gameOverText;
        gameOverText.setFont(font);
        gameOverText.setString("Vous êtes perdu !!");
        gameOverText.setCharacterSize(70);
        gameOverText.setFillColor(sf::Color::Black);
        gameOverText.setPosition(WIDTH / 2 - gameOverText.getGlobalBounds().width / 2, window.getSize().y / 2 - 50);
        window.draw(gameOverText);
        window.display();
        return;
    }
    if (isGameOver == 2)
    {
        sf::Text tempFin;
        tempFin.setFont(font);
        tempFin.setString("Temps écoulé !! Fin du jeu");
        tempFin.setCharacterSize(70);
        tempFin.setFillColor(sf::Color::Black);
        tempFin.setPosition(WIDTH / 2 - tempFin.getGlobalBounds().width / 2, window.getSize().y / 2 - 50);
        window.draw(tempFin);
        window.display();
        return;
    }
    if (isGameOver == 3)
    {
        sf::Text victoryText;
        victoryText.setFont(font);
        victoryText.setString("Vous avez gagné !!");
        victoryText.setCharacterSize(80);
		victoryText.setStyle(sf::Text::Bold);
        victoryText.setFillColor(sf::Color::White);
        victoryText.setPosition(400 - victoryText.getGlobalBounds().width / 2, window.getSize().y / 2 - 50);
        window.draw(victoryText);
        window.display();
        return;
    }
    window.display();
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