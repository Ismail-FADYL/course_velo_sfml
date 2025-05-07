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
    titleText.setFont(font);
	titleText.setCharacterSize(30);
	titleText.setFillColor(sf::Color::White);
	titleText.setStyle(sf::Text::Bold);
	titleText.setPosition(width / 3 - titleText.getGlobalBounds().width / 2, height * 0.03f);
    titleText.setString("À propos du jeu :");
    aboutText.setFont(font);
    aboutText.setCharacterSize(21);
    aboutText.setFillColor(sf::Color::White);
    aboutText.setString(
        
        "Ce jeu de course à moto est conçu pour tester vos compétences\n"
        "en évitant les obstacles et en atteignant la ligne d'arrivée\n"
        "dans le temps imparti.\n\n"
        " * Pour lancer le jeu, cliquez sur le bouton \"Jouer\".\n"
        " * Pour changer le style de jeu, cliquez sur le bouton \"Styles\".\n"
        " * Pour toute question, contactez-nous à : \n \ti.fadyl5695@uca.ac.ma || a.ettoumi8595@uca.ac.ma \n"
        " * Pour quitter le jeu, cliquez sur le bouton \"Quitter\".\n"
        " * Pour revenir au menu principal, appuyez sur Échap.\n\n"
        "Amusez-vous bien !\n\n"
		"Développé par :\n"
        "1. FADYL Ismail\n"
        "2. ET-TOUMI Abdeljalil\n");



    aboutText.setPosition(width / 2 - aboutText.getGlobalBounds().width / 2, height / 8);
}
void About::draw(sf::RenderWindow& window)
{
    window.draw(aboutText);
	window.draw(titleText);
}