//#ifndef ROAD_H
//#define ROAD_H
//
//#include <SFML/Graphics.hpp>
//#include <vector>
//#include "Collision.h"
//
//class Road
//{
//public:
//    // Constructeur et destructeur
//    Road(float width, float height);
//    ~Road();
//
//    // Méthodes principales
//    void draw(sf::RenderWindow& window); // Dessiner la route et les obstacles
//    void addObstacle(float x, float y, float width, float height); // Ajouter un obstacle
//    bool checkCollision(const sf::FloatRect& playerBounds) const; // Vérifier les collisions
//    void update(sf::Time deltaTime); // Mettre à jour les obstacles
//
//private:
//    // Attributs
//    sf::RectangleShape roadShape; // Représentation graphique de la route
//    std::vector<Collision> obstacles; // Liste des obstacles (utilisant la classe Collision)
//};
//
//#endif
