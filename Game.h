#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Road.h"
#include <SFML/Graphics.hpp>

#include <iostream>

class Game
{
public:
    Game();
    ~Game();

    void run(); // Méthode principale pour exécuter le jeu
    void processEvents(); // Gérer les événements utilisateur
    void update(sf::Time deltaTime); // Mettre à jour la logique du jeu
    void render(); // Dessiner les éléments du jeu
private:
    sf::RenderWindow window; // Fenêtre du jeu
    sf::RectangleShape background; // Rectangle pour l'arrière-plan
    std::vector<sf::RectangleShape> walls; // Vecteur pour stocker les murs
    sf::RectangleShape startArea; // Rectangle pour la zone de départ
    sf::RectangleShape finishArea; // Rectangle pour la zone d'arrivée
    float wallSpeed = 100.0f;
    //sf::Texture backgroundTexture; // Texture pour l'arrière-plan
    //sf::Sprite backgroundSprite; // Sprite pour l'arrière-plan
    Player player; // Instance du joueur
    //Road road; // Instance de la route
};

#endif
