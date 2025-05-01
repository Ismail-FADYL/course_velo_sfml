#include "About.h"
#include <iostream>

About::About(float width, float height)
{
    try
    {
        font.loadFromFile("ComicRelief-Regular.ttf");
    }
	catch (const std::exception& e)
	{
		std::cerr << "Erreur de chargement de la police : " << e.what() << std::endl;
	}
    aboutText.setFont(font);
    aboutText.setCharacterSize(24);
    aboutText.setFillColor(sf::Color::White);
    aboutText.setString("A propos du jeu:\n" 
        "Ce jeu de course à vélo est conçu pour tester\n"
        "vos compétences en évitant les obstacles\n"
        "et en terminant dans le temps imparti.\n" 
        "Amusez-vous bien !");
    aboutText.setPosition(width / 2 - aboutText.getGlobalBounds().width / 2, height / 4);
}
void About::draw(sf::RenderWindow& window)
{
    window.draw(aboutText);
}
