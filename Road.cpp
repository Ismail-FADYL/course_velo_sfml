//#include "Road.h"
//#include <iostream>
//
//Road::Road(float width, float height)
//{
//    // Configuration de la route
//    roadShape.setSize(sf::Vector2f(width, height));
//    roadShape.setFillColor(sf::Color(50, 50, 50)); // Gris foncé
//    roadShape.setPosition(0.0f, 0.0f);
//
//    // Ajout de bordures pour la route
//    roadShape.setOutlineThickness(2.0f);
//    roadShape.setOutlineColor(sf::Color::White);
//}
//
//Road::~Road()
//{
//    // Le destructeur std::vector gère automatiquement la mémoire
//}
//
//void Road::draw(sf::RenderWindow& window)
//{
//    // Dessiner la route
//    window.draw(roadShape);
//
//    // Dessiner tous les obstacles
//    for (const auto& obstacle : obstacles)
//    {
//        obstacle.draw(window);  // Appelle la méthode draw() de la classe Collision
//    }
//}
//
//void Road::addObstacle(float x, float y, float width, float height)
//{
//    // Création d'un nouvel obstacle
//    obstacles.emplace_back(x, y, width, height); // Appelle le constructeur de Collision
//}
//
//bool Road::checkCollision(const sf::FloatRect& playerBounds) const
//{
//    // Vérifier les collisions avec chaque obstacle
//    for (const auto& obstacle : obstacles)
//    {
//        if (obstacle.getBounds().intersects(playerBounds))  // Utilise getBounds() pour vérifier les collisions
//        {
//            return true;
//        }
//    }
//    return false;
//}
//
//void Road::update(sf::Time deltaTime)
//{
//    // Mettre à jour tous les obstacles
//    for (auto& obstacle : obstacles)
//    {
//        obstacle.update(deltaTime);  // Appelle la méthode update() de la classe Collision
//    }
//}
