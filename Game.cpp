#include "Game.h"
#include "Style.h"

#include <iostream>

Game::Game(int style) : window(sf::VideoMode(800, 600), "Jeu de course à vélo", sf::Style::Titlebar), style(style),rectTime(0.0f), collisionCount(0), remainingTime(sf::seconds(60)), isGameOver(0)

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
        backgroundTexture1.loadFromFile("Fenetre/Style1.png");
        backgroundTexture2.loadFromFile("Fenetre/Style2.png");
        backgroundTexture3.loadFromFile("Fenetre/Style3.png");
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
                isGameOver = 1; // Marquer la fin du jeu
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
        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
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
    if (rectTime >= 1.2f) {
        // Créer un cercle à la position spécifiée
        sf::CircleShape circle;
        circle.setRadius(10); // Rayon du cercle
        circle.setFillColor(sf::Color::Green); // Couleur du cercle
        circle.setPosition(x, y); // Position initiale
        Circle.push_back(circle);

        rectTime = 0.0f; // Réinitialiser le temps
    }

    // Déplacer les cercles
    for (auto& circle : Circle) {
        circle.move(deplacement, moveSpeedY * deltaTime.asSeconds()); // Déplacement vertical
    }

    // Supprimer les cercles qui sortent de l'écran
    Circle.erase(std::remove_if(Circle.begin(), Circle.end(),
        [](const sf::CircleShape& circle) {
            return circle.getPosition().y + circle.getRadius() * 2 < 0 || // Si le cercle sort par le haut
                circle.getPosition().y > 600; // Si le cercle sort par le bas (fenêtre de 600px de hauteur)
        }),
        Circle.end());
}









void Game::initializeMaze()
{   
    
    switch (style)
    {
    case 1: // Labyrinthe 1
    {
		// Chargement de l'image de fond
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
            for (int i = 0; i < nombre; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20; // Espacement vertical entre les rectangles
            }
            positionX += 150; // Décalage horizontal
            positionY = 15;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }

         compteur = 0;
         positionY = 60;
         positionX = 225;
    
        while (compteur < 2) // Répéter pour 4 colonnes
        {
            for ( i = 0; i < 8 ; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                positionX += 20; 
            }
            positionX += 140;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }


        compteur = 0;
        positionY = window.getSize().y - 55;
        positionX = 75;

        while (compteur < 2) // Répéter pour 4 colonnes
        {
            for (i = 0; i < 8; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                positionX += 20;
            }
            positionX += 140;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }

		//Le rectangle de victoire
		Victoire.push_back(createRectangle(window.getSize().x - 185, window.getSize().y - 55, 170, 40, sf::Color::White));
        
        // Liste des positions X pour les cercles
        std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5};

        // Appeler generateCircles pour chaque position X
        for (float x : positionsX) {
            generateCircles(x, window.getSize().y, -100.0f, 0, sf::seconds(0.02f));
        }


        //pout le temp
        mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Green));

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
		// Chargement de l'image de fond
		backgroundSprite.setTexture(backgroundTexture2);
        int i, compteur = 0;
        float positionY = 50;
        float positionX = 15;
		int nombre = 34;
        while (compteur < 6) // Répéter pour 4 colonnes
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
            for (i = 0; i < nombre; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
            }

            positionY += 100; // Décalage horizontal
            positionX = 15;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }


        compteur = 0;
        positionY = 150;
        positionX = 60;

        while (compteur < 2) // Répéter pour 4 colonnes
        {
            for (i = 0; i < 5; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20;
            }
            positionY += 100;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }

		positionY = 50;
        for (i = 0; i < 5; i++) // Ajouter 29 rectangles par colonne
        {
              Routes.push_back(createRectangle(window.getSize().x - 110, positionY, 5, 10, sf::Color::White));
              positionY += 20;
        }

        compteur = 0;
        positionY = 250;
        positionX = window.getSize().x - 90;

        while (compteur < 2) // Répéter pour 4 colonnes
        {
            for (i = 0; i < 5; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20;
            }
            positionY += 100;   // Réinitialiser la position verticale
            compteur++;       // Incrémenter le compteur de colonnes
        }
         
        std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5 };

        // Appeler generateCircles pour chaque position X
        for (float x : positionsX) {
            generateCircles(x, window.getSize().y, -100.0f, 0, sf::seconds(0.02f));
        }

        //Pour le temp
        mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Blue));
        
		//Pour le rectangle de victoire
        Victoire.push_back(createRectangle(15, window.getSize().y - 85, 40, 70, sf::Color::White));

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
		// Chargement de l'image de fond
		backgroundSprite.setTexture(backgroundTexture3);

		int compteur = 0;
        float positionX = 15;
        while (compteur < 2)
        {
            for (int i = 0; i < 15; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, 60, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
            }
            positionX = window.getSize().x / 2 + 85;
            ++compteur;
        }
        
         float positionY = 60;
         positionX = window.getSize().x / 2 - 100; // Position initiale de la première colonne
         compteur = 0;

        while (compteur < 2) // Répéter pour 2 colonnes
        {
            for (int i = 0; i < 10; i++) // Ajouter 15 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20; // Espacement vertical entre les rectangles
            }
            compteur++;
            positionX = window.getSize().x / 2 + 85;
            positionY = 60; 
        }



		positionX = 72.5;
        compteur = 0;
        while (compteur < 2)
        {
            for (int i = 0; i < 12; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, 250, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
            }
			positionX = window.getSize().x / 2 + 85;
			++compteur;
        }


        positionY = 250;
        positionX = 72.5; // Position initiale de la première colonne
        compteur = 0;

        while (compteur < 2) // Répéter pour 2 colonnes
        {
            for (int i = 0; i < 5; i++) // Ajouter 15 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20; // Espacement vertical entre les rectangles
            }
            compteur++;
            positionX = window.getSize().x - 80;
            positionY = 250;
        }





        positionX = 72.5;
        compteur = 0;
        while (compteur < 2)
        {
            for (int i = 0; i < 12; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, 335, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
            }
            positionX = window.getSize().x / 2 + 85;
            ++compteur;
        }


        positionY = 335;
        positionX = window.getSize().x / 2 - 100; // Position initiale de la première colonne
        compteur = 0;

        while (compteur < 2) // Répéter pour 2 colonnes
        {
            for (int i = 0; i < 5; i++) // Ajouter 15 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20; // Espacement vertical entre les rectangles
            }
            compteur++;
            positionX = window.getSize().x / 2 + 85;
            positionY = 335;
        }





        positionX = 72.5;
        compteur = 0;
        while (compteur < 2)
        {
            for (int i = 0; i < 12; i++) // Ajouter 29 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, 435, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
            }
            positionX = window.getSize().x / 2 + 85;
            ++compteur;
        }


        positionY = 435;
        positionX = 72.5; // Position initiale de la première colonne
        compteur = 0;

        while (compteur < 2) // Répéter pour 2 colonnes
        {
            for (int i = 0; i < 6; i++) // Ajouter 15 rectangles par colonne
            {
                Routes.push_back(createRectangle(positionX, positionY, 5, 10, sf::Color::White));
                positionY += 20; // Espacement vertical entre les rectangles
            }
            compteur++;
            positionX = window.getSize().x - 80;
            positionY = 435;
        }
		positionX = 72.5;
        for (int i = 0; i < 33; i++) // Ajouter 29 rectangles par colonne
         {
                Routes.push_back(createRectangle(positionX, 540, 10, 5, sf::Color::White));
                positionX += 20; // Espacement vertical entre les rectangles
         }
            
       
        
        //========================================================================
        std::vector<float> positionsH = { 37.5f, 150.5f, 220.5f, 312.5f, 380.5f,440.5f,500.5f,562.5,637.5f,712.5 };

        // Appeler generateCircles pour chaque position X
        for (float x : positionsH) {
            generateCircles(x, window.getSize().y, -100.0f, 0, sf::seconds(0.02f));
        }
       
		//========================================================================
      
        //Pour le temp
        mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Red));
		//Pour le rectangle de victoire
		Victoire.push_back(createRectangle(window.getSize().x - 100,15, 85, 85, sf::Color::White));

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
		// Chargement de l'image de fond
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
            if (compteur == 1)//gfdtryujhgftryu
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
		//====================================================================
        std::vector<float> positionsX = { 37.5f, 112.5f, 187.5f, 262.5f, 337.5f,412.5f,487.5f,562.5,637.5f,712.5 };

        // Appeler generateCircles pour chaque position X
        for (float x : positionsX) {
            generateCircles(x, window.getSize().y, -100.0f, 0, sf::seconds(0.02f));
        }

		//====================================================================

       
        //Pour le temp
        mazeRectangles.push_back(createRectangle(window.getSize().x - 75, 0, 100, 60, sf::Color::Yellow));
		//Pour le rectangle de victoire
		Victoire.push_back(createRectangle(15, window.getSize().y / 2 + 15, 150, 40, sf::Color::White));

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




void Game::update(sf::Time deltaTime)
{
       

        if (isGameOver == 1)
         {
                // Vérifie si 3 secondes se sont écoulées depuis la fin du jeu
                if (endGameClock.getElapsedTime().asSeconds() >= 1.5f)
                {
                    window.close(); // Ferme la fenêtre après le délai
                }
                return; // Ne pas continuer à mettre à jour le jeu
        }

        // Décrémenter le temps restant
        remainingTime -= gameClock.restart();

        // Vérifier si le temps est écoulé
        if (remainingTime <= sf::Time::Zero)
        {
            std::cout << "Temps écoulé ! Fin du jeu." << std::endl;
            window.close(); // Fermer la fenêtre ou gérer la fin du jeu
        }
	


	    Collision();
		initializeMaze();
        // Gestion des touches
        float speed = 200.0f * deltaTime.asSeconds();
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
            player.setScale(-0.15f, 0.15f); // Inverser horizontalement
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            player.move(speed, 0.0f);
            player.setRotation(0.0f);
            player.setScale(0.15f, 0.15f);
        }
}


void Game::render()
{
	window.draw(backgroundSprite);
	//window.clear(sf::Color::Color(128,128,128));
     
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
    
	
    sf::Text timerText;
    timerText.setFont(font); // Utiliser la police chargée
    timerText.setString(std::to_string(static_cast<int>(remainingTime.asSeconds())) + "s");
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(window.getSize().x - 65 , 15); // Position en haut à gauche
    window.draw(timerText);
    if (isGameOver == 1)
    {
        // Afficher "Vous êtes perdu"
        sf::Text gameOverText;
        gameOverText.setFont(font); // Utiliser la police chargée
        gameOverText.setString("Vous êtes perdu !");
        gameOverText.setCharacterSize(50);
        gameOverText.setFillColor(sf::Color::Red);
        gameOverText.setPosition(window.getSize().x / 2 - 150, window.getSize().y / 2 - 50);

        window.draw(gameOverText);
        window.display();
        return; // Ne pas dessiner le reste du jeu
    }
    for (const auto& circle : Circle) {
        window.draw(circle);
    }
	
    player.draw(window);
	
	
    window.display();
}




















































//  sf::RectangleShape rectangle;
  //  rectangle.setSize(sf::Vector2f(50, 50));
  //  rectangle.setFillColor(sf::Color::Green);

  //  rectangles.push_back(rectangle);
  //  // Initialisation des rectangles
  //  if (rectTime < 5)
  //      rectTime++;
  // 
  //  
  //  switch (style)
  //  {
  //  case 1:
  //      background.setFillColor(sf::Color::Blue);
        //Fin.setFillColor(sf::Color::White);
        //Fin.setSize(sf::Vector2f(10, window.getSize().y));
        //Fin.setPosition(window.getSize().x - 5, 0);

  //      if (rectTime >= 5)
  //      {
  //          rectangle.setPosition(0, rand() % (window.getSize().y - 50));
  //          rectangles.push_back(sf::RectangleShape(rectangle));
  //          rectTime =0; 
  //      }
  //      for (auto& rectangle : rectangles)
  //      {
  //          rectangle.move(3, 0); 
  //      }
  //      
  //      break;

  //  case 2:
  //      background.setFillColor(sf::Color::Magenta);
  //      Fin.setFillColor(sf::Color::White);
  //      Fin.setSize(sf::Vector2f(10, window.getSize().y));
  //      Fin.setPosition(0, 0);
  //      if (rectTime >= 5)
  //      {
  //          rectangle.setPosition(window.getSize().x, rand() % (window.getSize().y - 50));
  //          rectangles.push_back(sf::RectangleShape(rectangle));
  //          rectTime = 0;
  //      }
  //      for (auto& rectangle : rectangles)
  //      {
  //          rectangle.move(-5, 0);
  //      }
  //      
  //      break;

  //  case 3:
  //      background.setFillColor(sf::Color::Red);
  //      Fin.setFillColor(sf::Color::White);
  //      Fin.setSize(sf::Vector2f(window.getSize().x, 10));
  //      Fin.setPosition(0, window.getSize().y-5);
  //      if (rectTime >= 5)
  //      {
  //          rectangle.setPosition(rand() % (window.getSize().x - 50), 0);
  //          rectangles.push_back(sf::RectangleShape(rectangle));
  //          rectTime = 0;
  //      }
  //      for (auto& rectangle : rectangles)
  //      {
  //          rectangle.move(0, 5);
  //      }
  //      
  //      break;

  //  case 4:
  //      background.setFillColor(sf::Color::White);
  //      Fin.setFillColor(sf::Color::Blue);
  //      Fin.setSize(sf::Vector2f(window.getSize().x,10));
  //      Fin.setPosition(0, 0);
  //      if (rectTime >= 5)
  //      {
  //          rectangle.setPosition(rand() % (window.getSize().x - 50), window.getSize().y);
  //          rectangles.push_back(sf::RectangleShape(rectangle));
  //          rectTime = 0;
  //      }
  //      for (auto& rectangle : rectangles)
  //      {
  //          rectangle.move(0, -5);
  //      }
  //     
  //      break;
  //  }


































//
//
//switch (style)
//{
//case 1:
//    // Rectangle 1 : Mur vertical à gauche
//    sf::RectangleShape Rectangle1;
//    Rectangle1.setSize(sf::Vector2f(15, window.getSize().y - 50));
//    Rectangle1.setFillColor(sf::Color::Green);
//    Rectangle1.setPosition(15, 10);
//    mazeRectangles.push_back(Rectangle1);
//
//    // Rectangle 2 : Mur horizontal en haut
//    sf::RectangleShape Rectangle2;
//    Rectangle2.setSize(sf::Vector2f(window.getSize().x - 100, 15));
//    Rectangle2.setFillColor(sf::Color::Green);
//    Rectangle2.setPosition(15, 10);
//    mazeRectangles.push_back(Rectangle2);
//
//    // Rectangle 3 : Mur vertical à droite
//    sf::RectangleShape Rectangle3;
//    Rectangle3.setSize(sf::Vector2f(15, window.getSize().y - 50));
//    Rectangle3.setFillColor(sf::Color::Green);
//    Rectangle3.setPosition(window.getSize().x - 30, 10);
//    mazeRectangles.push_back(Rectangle3);
//
//    // Rectangle 4 : Mur horizontal en bas
//    sf::RectangleShape Rectangle4;
//    Rectangle4.setSize(sf::Vector2f(window.getSize().x - 100, 15));
//    Rectangle4.setFillColor(sf::Color::Green);
//    Rectangle4.setPosition(15, window.getSize().y - 25);
//    mazeRectangles.push_back(Rectangle4);
//
//    // Rectangle 5 : Mur vertical au centre
//    sf::RectangleShape Rectangle5;
//    Rectangle5.setSize(sf::Vector2f(15, window.getSize().y / 2));
//    Rectangle5.setFillColor(sf::Color::Green);
//    Rectangle5.setPosition(window.getSize().x / 2, window.getSize().y / 4);
//    mazeRectangles.push_back(Rectangle5);
//
//    // Rectangle 6 : Mur horizontal au centre
//    sf::RectangleShape Rectangle6;
//    Rectangle6.setSize(sf::Vector2f(window.getSize().x / 2, 15));
//    Rectangle6.setFillColor(sf::Color::Green);
//    Rectangle6.setPosition(window.getSize().x / 4, window.getSize().y / 2);
//    mazeRectangles.push_back(Rectangle6);
//
//   
//
//    break;
//
//case 2:
//    background.setFillColor(sf::Color::Magenta);
//    Fin.setFillColor(sf::Color::White);
//    Fin.setSize(sf::Vector2f(10, window.getSize().y));
//    Fin.setPosition(0, 0);
//    if (rectTime >= 5)
//    {
//        rectangle.setPosition(window.getSize().x, rand() % (window.getSize().y - 50));
//        rectangles.push_back(sf::RectangleShape(rectangle));
//        rectTime = 0;
//    }
//    for (auto& rectangle : rectangles)
//    {
//        rectangle.move(-5, 0);
//    }
//
//    break;
//
//case 3:
//    background.setFillColor(sf::Color::Red);
//    Fin.setFillColor(sf::Color::White);
//    Fin.setSize(sf::Vector2f(window.getSize().x, 10));
//    Fin.setPosition(0, window.getSize().y - 5);
//    if (rectTime >= 5)
//    {
//        rectangle.setPosition(rand() % (window.getSize().x - 50), 0);
//        rectangles.push_back(sf::RectangleShape(rectangle));
//        rectTime = 0;
//    }
//    for (auto& rectangle : rectangles)
//    {
//        rectangle.move(0, 5);
//    }
//
//    break;
//
//case 4:
//    background.setFillColor(sf::Color::White);
//    Fin.setFillColor(sf::Color::Blue);
//    Fin.setSize(sf::Vector2f(window.getSize().x, 10));
//    Fin.setPosition(0, 0);
//    if (rectTime >= 5)
//    {
//        rectangle.setPosition(rand() % (window.getSize().x - 50), window.getSize().y);
//        rectangles.push_back(sf::RectangleShape(rectangle));
//        rectTime = 0;
//    }
//    for (auto& rectangle : rectangles)
//    {
//        rectangle.move(0, -5);
//    }
//
//    break;
//}
//
//
//
//
//
//
//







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

