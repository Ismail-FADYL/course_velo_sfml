#include "Affichage.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>

using namespace sf;
namespace {
const Color nuit(13, 21, 32), papier(255, 248, 232), gris(184, 199, 211);
const Color orVif(255, 186, 52), rouge(255, 80, 64);

void rectangle(RenderTarget& cible, float x, float y, float l, float h, Color couleur) {
    RectangleShape r({l, h});
    r.setPosition(x, y);
    r.setFillColor(couleur);
    cible.draw(r);
}

void rond(RenderTarget& cible, float x, float y, float rayon, Color couleur) {
    CircleShape forme(rayon);
    forme.setPosition(x - rayon, y - rayon);
    forme.setFillColor(couleur);
    cible.draw(forme);
}

void charger(Texture& image, const std::string& chemin) {
    if (!image.loadFromFile(chemin)) throw std::runtime_error("Image introuvable : " + chemin);
    image.setSmooth(true);
}

void imageDeFond(RenderTarget& cible, const Texture& image) {
    Sprite sprite(image);
    sprite.setScale(800.f / image.getSize().x, 600.f / image.getSize().y);
    cible.draw(sprite);
}
} // fin des fonctions locales

Affichage::Affichage(RenderWindow& cible, const std::array<Circuit, 4>& circuits)
    : fenetre(cible), pistes(circuits) {
    if (!titre.loadFromFile("ressources/titre.ttf") || !texte.loadFromFile("ressources/texte.ttf"))
        throw std::runtime_error("Polices introuvables dans le dossier ressources.");
    charger(photo, "ressources/menu.jpg");
    for (int i = 0; i < 4; ++i) preparerPlan(i);
    preparerVelo();
}

// Appelée une seule fois par circuit. Le résultat sert aussi de miniature.
void Affichage::preparerPlan(int numero) {
    RenderTexture& plan = plans[numero];
    const Circuit& c = pistes[numero];
    if (!plan.create(800, 600)) throw std::runtime_error("Creation du circuit impossible.");
    Texture paysage;
    charger(paysage, "ressources/" + std::to_string(numero + 1) + ".jpg");
    plan.clear(nuit);
    imageDeFond(plan, paysage);
    rectangle(plan, 0, 0, 800, 600, {7, 17, 30, 213});

    // Chaque segment relie deux virages consécutifs, horizontalement ou verticalement.
    for (std::size_t i = 1; i < c.trajet.size(); ++i) {
        Vector2f depart = c.trajet[i - 1], delta = c.trajet[i] - depart;
        float longueur = std::abs(delta.x) + std::abs(delta.y);
        Vector2f sens = delta / longueur;
        for (float d = 0; d + 10 < longueur; d += 24) {
            Vector2f p = depart + sens * (d + 5);
            float l = delta.x == 0 ? 3.f : 11.f;
            float h = delta.x == 0 ? 11.f : 3.f;
            rectangle(plan, p.x - l / 2, p.y - h / 2, l, h, {207, 223, 236, 120});
        }
    }

    // Damier d'arrivée. Chaque case mesure 10 pixels, sauf sur le dernier bord.
    const FloatRect& a = c.arrivee;
    for (int x = 0; x < a.width; x += 10)
        for (int y = 0; y < a.height; y += 10)
            rectangle(plan, a.left + x, a.top + y, std::min(10.f, a.width - x),
                      std::min(10.f, a.height - y), (x + y) % 20 == 0 ? papier : nuit);

    for (const FloatRect& m : c.murs)
        rectangle(plan, m.left, m.top + 4, m.width, m.height, {0, 4, 15, 160});
    for (const FloatRect& m : c.murs) {
        rectangle(plan, m.left, m.top, m.width, m.height, c.couleur);
        rectangle(plan, m.left, m.top, m.width, 2, {255, 255, 255, 85});
    }
    // Marquage de départ et numéro de la piste.
    rond(plan, 60, 60, 21, c.couleur);
    rond(plan, 60, 60, 19, nuit);
    Text numeroPiste("0" + std::to_string(numero + 1), titre, 33);
    numeroPiste.setPosition(741, 8);
    numeroPiste.setFillColor(nuit);
    plan.draw(numeroPiste);
    plan.display();
    plan.setSmooth(true);
}

// Dessin du cycliste vu de dessus. On prépare une image agrandie pour lisser les bords.
void Affichage::preparerVelo() {
    if (!velo.create(176, 176)) throw std::runtime_error("Creation du velo impossible.");
    velo.setView(View(FloatRect(-22, -22, 44, 44)));
    velo.clear(Color::Transparent);
    rectangle(velo, -19, -3, 38, 6, nuit);       // pneus
    rectangle(velo, -18, -1, 36, 2, papier);
    rectangle(velo, 10, -10, 3, 20, nuit);      // guidon
    for (int cote : {-1, 1}) {
        rond(velo, -7, cote * 5.f, 4, nuit);
        rectangle(velo, -1, cote * 8.f - 2, 14, 4, papier);
        rond(velo, 11, cote * 8.f, 2.5f, orVif);
    }
    rond(velo, -3, 0, 9, nuit);
    rond(velo, -3, 0, 8, orVif);                // maillot
    rectangle(velo, -7, -6, 2, 12, rouge);
    rond(velo, 5, 0, 6.5f, nuit);
    rond(velo, 5, 0, 5.5f, papier);             // casque
    rectangle(velo, 2, -1, 7, 2, nuit);
    velo.display();
    velo.setSmooth(true);
}

void Affichage::ecrire(const std::string& s, const Font& police, unsigned taille,
                       float x, float y, Color couleur, bool centre) {
    Text t(String::fromUtf8(s.begin(), s.end()), police, taille);
    t.setFillColor(couleur);
    FloatRect b = t.getLocalBounds();
    if (centre) x -= b.width / 2;
    t.setPosition(std::round(x - b.left), std::round(y - b.top));
    fenetre.draw(t);
}

void Affichage::fond() {
    Sprite image(photo);
    image.setScale(700.f / photo.getSize().y, 700.f / photo.getSize().y);
    image.setPosition(-90, 0);
    fenetre.draw(image);
    Color sombre(9, 16, 27, 248), clair(9, 16, 27, 5);
    Vertex voile[] = {{{0, 0}, sombre}, {{650, 0}, clair},
                      {{650, 700}, clair}, {{0, 700}, sombre}};
    fenetre.draw(voile, 4, Quads);
}

void Affichage::bandeau(const std::string& gauche, const std::string& droite) {
    rectangle(fenetre, 0, 664, 800, 36, nuit);
    ecrire(gauche, texte, 14, 20, 675, gris);
    ecrire(droite, texte, 14, 638, 675, papier);
}

void Affichage::menu(int choix, int numero) {
    fond();
    for (int i = 0; i < 3; ++i)
        rectangle(fenetre, 54.f + 14 * i, 53, 9, 16, orVif);
    ecrire("CONTRE-LA-MONTRE", texte, 15, 110, 55, papier);
    ecrire("COURSE", titre, 112, 51, 92, papier);
    ecrire("À VÉLO", titre, 112, 51, 184, orVif);

    const std::string options[] = {"Jouer", "Choisir le circuit", "À propos", "Quitter"};
    for (int i = 0; i < 4; ++i) {
        float y = 323.f + i * 60;
        bool actif = choix == i;
        rectangle(fenetre, 52, y, 298, 51, actif ? orVif : Color(11, 21, 32, 196));
        ecrire(options[i], texte, 21, 74, y + 14, actif ? nuit : papier);
        if (actif) ecrire(">", titre, 27, 317, y + 17, nuit);
    }
    rond(fenetre, 60, 605, 6, pistes[numero].couleur);
    ecrire("0" + std::to_string(numero + 1) + "   /   " + pistes[numero].nom, texte, 17, 78, 597, papier);
    bandeau("Flèches haut et bas    /    Naviguer", "Entrée    /    Valider");
}

void Affichage::circuits(int choix) {
    ecrire("CHOISIR LE CIRCUIT", titre, 45, 47, 28, papier);
    ecrire("60 secondes    /    5 vies", texte, 17, 563, 39, gris);
    for (int i = 0; i < 4; ++i) {
        float x = 48.f + i % 2 * 369, y = 99.f + i / 2 * 276;
        const Circuit& c = pistes[i];
        bool actif = choix == i;
        rectangle(fenetre, x - 4, y - 4, 342, 254, actif ? orVif : Color(40, 54, 69));
        rectangle(fenetre, x, y, 334, 246, {22, 32, 46});
        Sprite plan(plans[i].getTexture());
        plan.setPosition(x + 43, y + 10);
        plan.setScale(0.31f, 0.31f);
        fenetre.draw(plan);
        rectangle(fenetre, x, y + 206, 334, 40, actif ? orVif : Color(40, 54, 69));
        ecrire(c.nom, texte, 18, x + 12, y + 217, actif ? nuit : papier);
        ecrire(c.avecBalles ? "Avec balles" : "Murs seuls", texte, 14, x + 240, y + 219, actif ? nuit : gris);
    }
    bandeau("Flèches    /    Choisir           Échap    /    Retour", "Entrée    /    Valider");
}

void Affichage::aide() {
    fond();
    rectangle(fenetre, 0, 0, 800, 664, {9, 16, 27, 170});
    ecrire("À PROPOS", titre, 66, 55, 62, orVif);
    ecrire("Rejoins le damier en moins de 60 secondes.", texte, 25, 56, 175, papier);
    ecrire("Les pointillés indiquent un chemin possible.", texte, 19, 56, 228, papier);
    ecrire("Un mur ou une balle te ramène au départ et te coûte une vie.", texte, 19, 56, 264, papier);
    ecrire("Au cinquième choc, la partie est terminée.", texte, 19, 56, 300, papier);
    const std::string touches[] = {"FLÈCHES", "P", "R", "ÉCHAP"};
    const std::string actions[] = {"Diriger le vélo", "Mettre en pause ou reprendre",
                                   "Recommencer le circuit", "Retourner au menu"};
    for (int i = 0; i < 4; ++i) {
        ecrire(touches[i], titre, 25, 56, 376.f + i * 49, orVif);
        ecrire(actions[i], texte, 18, 181, 378.f + i * 49, papier);
    }
    ecrire("Réalisé par : Ismail FADYL et Abdeljalil Et_toumi", texte, 19, 56, 570, orVif);
    ecrire("Projet de programmation C++    /    SFML 2.6.2", texte, 15, 56, 608, gris);
    bandeau("Course à vélo", "Échap    /    Retour");
}

void Affichage::course(const Partie& partie, int numero, bool pause) {
    const Circuit& c = pistes[numero];
    int restant = partie.temps().reste();
    int secondes = (restant + FREQUENCE - 1) / FREQUENCE;
    Color couleurTemps = secondes <= 10 ? rouge : orVif;
    ecrire(c.nom, titre, 32, 23, 18, c.couleur);
    ecrire(std::to_string(secondes) + " s", titre, 36, 400, 16, couleurTemps, true);
    ecrire("VIES", texte, 14, 620, 25, gris);
    for (int i = 0; i < VIES; ++i)
        rectangle(fenetre, 667.f + 23 * i, 23, 16, 16, i < partie.viesRestantes() ? orVif : Color(51, 67, 81));
    rectangle(fenetre, 0, 60, 800.f * restant / (FREQUENCE * DUREE), 4, couleurTemps);

    Sprite plan(plans[numero].getTexture());
    plan.setPosition(0, 64);
    fenetre.draw(plan);
    for (const Balle& b : partie.obstacles()) {
        Vector2f p = b.position();
        if (p.y < 10 || p.y > 590) continue;
        rond(fenetre, p.x, p.y + 64, b.taille() + 2, nuit);
        rond(fenetre, p.x, p.y + 64, b.taille(), rouge);
        rectangle(fenetre, p.x - 6, p.y + 62, 12, 4, papier);
    }
    Vector2f p = partie.cycliste().position() + Vector2f(0, 64);
    Sprite pilote(velo.getTexture());
    pilote.setOrigin(88, 88);
    pilote.setScale(0.25f, 0.25f);
    pilote.setRotation(partie.cycliste().orientation());
    pilote.setPosition(p);
    if (partie.protege()) rond(fenetre, p.x, p.y, 20, {255, 92, 63, 190});
    fenetre.draw(pilote);
    bandeau("Flèches    /    Diriger          P    /    Pause          R    /    Rejouer", "Échap    /    Menu");
    if (pause || partie.resultat() != Etat::EnCours) bilan(partie, pause);
}

void Affichage::bilan(const Partie& partie, bool pause) {
    std::string message = "PAUSE";
    if (partie.resultat() == Etat::Victoire) message = "VICTOIRE !";
    if (partie.resultat() == Etat::Chocs) message = "PLUS DE VIES";
    if (partie.resultat() == Etat::TempsEcoule) message = "TEMPS ÉCOULÉ";
    std::ostringstream resume;
    resume << "Temps de course   " << partie.temps() << "       /       Vies   " << partie.viesRestantes() << " sur " << VIES;
    rectangle(fenetre, 0, 0, 800, 700, {4, 9, 16, 175});
    rectangle(fenetre, 140, 218, 520, 264, nuit);
    rectangle(fenetre, 140, 218, 520, 5, orVif);
    ecrire(message, titre, 58, 400, 259, orVif, true);
    ecrire(resume.str(), texte, 17, 400, 337, papier, true);
    rectangle(fenetre, 207, 380, 386, 1, {57, 71, 85});
    ecrire(pause ? "P   /   Reprendre        Échap   /   Menu" : "Entrée   /   Rejouer        Échap   /   Menu",
           texte, 17, 400, 418, papier, true);
}
