#ifndef GAME_H
#define GAME_H
#include "Player.h"

#include <SFML/Graphics.hpp>

#include <iostream>
#include <vector>

class Game
{
private:
    sf::RenderWindow window;
    sf::Font font;
    std::vector<sf::RectangleShape> Routes;
    std::vector<sf::CircleShape> Circle;
    std::vector<sf::RectangleShape> Victoire;
    sf::Texture backgroundTexture1;
	sf::Texture backgroundTexture2;
	sf::Texture backgroundTexture3;
	sf::Texture backgroundTexture4;
    sf::Sprite backgroundSprite;
    float rectTime;
    std::vector<sf::RectangleShape> mazeRectangles;
	sf::RectangleShape createRectangle(float x, float y, float width, float height, const sf::Color& color);
    Player player;
	int style; 
	int collisionCount;
    sf::Time remainingTime; // Temps restant
    sf::Clock gameClock;    // Horloge pour mesurer le temps écoulé
    int isGameOver;
    sf::Clock endGameClock;
    

public:
    Game(int style);
    ~Game();
    void run(); 
    void processEvents(); 
    void update(sf::Time deltaTime); 
    void render();
	void lesStyles();
	void Collision();
    void generateCircles(float x, float y, float moveSpeedY, float deplacement, sf::Time deltaTime);
	void victoire();
};

#endif
