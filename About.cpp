#include "About.h"
#include <iostream>

About::About(float width, float height)
{
    // Charger la police
    if (!font.loadFromFile("ComicRelief-Regular.ttf")) // Remplacez par le chemin de votre police
    {
        std::cerr << "Erreur : Impossible de charger la police." << std::endl;
    }

    // Initialiser le texte "À propos"
    aboutText.setFont(font);
    aboutText.setCharacterSize(24);
    aboutText.setFillColor(sf::Color::White);
    aboutText.setString("A propos du jeu:\n\n"
        "Ce jeu de course à vélo est conçu pour tester\n"
        "vos compétences en évitant les obstacles\n"
        "et en terminant dans le temps imparti.\n\n" 
        "Amusez-vous bien !");
    aboutText.setPosition(width / 2.0f - aboutText.getGlobalBounds().width / 2.0f, height / 4.0f);
}

About::~About()
{
    // Rien à nettoyer pour l'instant
}

void About::draw(sf::RenderWindow& window)
{
    window.draw(aboutText);
}

void About::setText(const std::string& text)
{
    aboutText.setString(text);
    // Recentrer le texte après modification
    aboutText.setPosition(aboutText.getPosition().x, aboutText.getPosition().y);
}
