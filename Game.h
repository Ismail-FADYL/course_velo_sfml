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
    sf::RectangleShape background; 
    int rectTime;
    std::vector<sf::RectangleShape> rectangles;
    Player player;
	int style; 
public:
    Game(int style);
    ~Game();
    void run(); 
    void processEvents(); 
    void update(sf::Time deltaTime); 
    void render();
};

#endif
