#include "Partie.h"
#include <algorithm>
#include <cmath>
#include <iomanip>

bool Disque::touche(const sf::FloatRect& mur) const {
    // On cherche le point du rectangle le plus proche du centre.
    float dx = centre.x - std::clamp(centre.x, mur.left, mur.left + mur.width);
    float dy = centre.y - std::clamp(centre.y, mur.top, mur.top + mur.height);
    return dx * dx + dy * dy <= rayon * rayon;
}

bool Disque::touche(const Disque& autre) const {
    sf::Vector2f ecart = centre - autre.centre;
    float somme = rayon + autre.rayon;
    return ecart.x * ecart.x + ecart.y * ecart.y <= somme * somme;
}

void Cycliste::avancer(sf::Vector2i direction) {
    if (direction == sf::Vector2i(0, 0)) return;
    sf::Vector2f v(direction);
    float longueur = std::sqrt(v.x * v.x + v.y * v.y);
    centre += v / longueur * (200.f / FREQUENCE);  // même vitesse en diagonale
    angle = std::atan2(v.y, v.x) * 180.f / 3.14159265f;
}

std::ostream& operator<<(std::ostream& sortie, const Chrono& chrono) {
    int centiemes = chrono.pas * 100 / FREQUENCE;
    char ancien = sortie.fill('0');
    sortie << centiemes / 100 << ',' << std::setw(2) << centiemes % 100 << " s";
    sortie.fill(ancien);
    return sortie;
}

Partie::Partie(const Circuit& circuit) : piste(&circuit) {
    balles.reserve(6); // une balle vit 6,2 s et il en arrive une toutes les 1,2 s
}

void Partie::avancerBalles() {
    for (Balle& balle : balles)
        balle.monter();

    // Toutes ont la même vitesse. La première entrée sort donc en premier.
    if (!balles.empty() && balles.front().sortie())
        balles.erase(balles.begin());

    constexpr int intervalle = FREQUENCE * 12 / 10;
    if (chrono.valeur() % intervalle == 0) {
        const float colonnes[] = {112, 712, 262, 487, 337, 637, 187, 32, 562, 432};
        int numero = chrono.valeur() / intervalle - 1;
        balles.emplace_back(colonnes[numero % 10]);
    }
}

void Partie::avancer(sf::Vector2i direction) {
    if (etat != Etat::EnCours) return;
    chrono.avancer();
    if (piste->avecBalles) avancerBalles();

    // Après un choc, laisser au joueur le temps de relâcher la touche.
    if (protection > 0) --protection;
    if (protection < FREQUENCE / 2) joueur.avancer(direction);

    bool choc = joueur.touche(piste->murs) || (!protege() && joueur.touche(balles));
    if (choc) {
        --vies;
        joueur = Cycliste();
        protection = FREQUENCE * 3 / 4;
        if (vies == 0) etat = Etat::Chocs;
    } else if (joueur.touche(piste->arrivee)) {
        etat = Etat::Victoire;
    }
    if (chrono.reste() == 0 && etat == Etat::EnCours)
        etat = Etat::TempsEcoule;
}
