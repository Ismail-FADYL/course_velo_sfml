#pragma once
#include "Circuit.h"
#include <ostream>

constexpr int FREQUENCE = 120;  // calculs par seconde
constexpr int DUREE = 60;
constexpr int VIES = 5;

// Les deux objets mobiles partagent la même géométrie.
class Disque {
protected:
    sf::Vector2f centre;
    float rayon;
public:
    Disque(sf::Vector2f p, float r) : centre(p), rayon(r) {}
    sf::Vector2f position() const { return centre; }
    float taille() const { return rayon; }
    bool touche(const sf::FloatRect& mur) const;
    bool touche(const Disque& autre) const;

    // Ce même parcours fonctionne pour un vector de murs ou de balles.
    template <typename T>
    bool touche(const std::vector<T>& objets) const {
        for (const T& objet : objets)
            if (touche(objet)) return true;
        return false;
    }
};

class Cycliste : public Disque {
    float angle = 0;
public:
    Cycliste() : Disque({60, 60}, 14) {}
    void avancer(sf::Vector2i direction);
    float orientation() const { return angle; }
};

class Balle : public Disque {
public:
    explicit Balle(float x) : Disque({x, 610}, 10) {}
    void monter() { centre.y -= 100.f / FREQUENCE; }
    bool sortie() const { return centre.y < -rayon; }
};

class Chrono {
    int pas = 0;
public:
    void avancer() { ++pas; }
    int valeur() const { return pas; }
    int reste() const { return DUREE * FREQUENCE - pas; }
    friend std::ostream& operator<<(std::ostream& sortie, const Chrono& chrono);
};

enum class Etat { EnCours, Victoire, Chocs, TempsEcoule };

class Partie {
    const Circuit* piste;  // référence un circuit du jeu, sans le recopier
    Cycliste joueur;
    std::vector<Balle> balles;
    Chrono chrono;
    int vies = VIES;
    int protection = 0;
    Etat etat = Etat::EnCours;
    void avancerBalles();
public:
    explicit Partie(const Circuit& circuit);
    void avancer(sf::Vector2i direction);
    const Cycliste& cycliste() const { return joueur; }
    const std::vector<Balle>& obstacles() const { return balles; }
    const Chrono& temps() const { return chrono; }
    int viesRestantes() const { return vies; }
    bool protege() const { return protection > 0; }
    Etat resultat() const { return etat; }
};
