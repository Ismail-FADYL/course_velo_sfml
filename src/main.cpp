#include "Affichage.h"
#include <algorithm>
#include <filesystem>
#include <iostream>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace sf;
enum class Ecran { Menu, Circuits, Aide, Course, Pause };

Vector2i lireDirection() {
    int x = Keyboard::isKeyPressed(Keyboard::Right) - Keyboard::isKeyPressed(Keyboard::Left);
    int y = Keyboard::isKeyPressed(Keyboard::Down) - Keyboard::isKeyPressed(Keyboard::Up);
    return {x, y};
}

// Le terrain garde ses proportions, même lorsque la fenêtre est agrandie.
void ajusterVue(RenderWindow& fenetre) {
    Vector2u taille = fenetre.getSize();
    if (taille.x == 0 || taille.y == 0) return;
    float echelle = std::min(taille.x / 800.f, taille.y / 700.f);
    float l = 800 * echelle / taille.x, h = 700 * echelle / taille.y;
    View vue(FloatRect(0, 0, 800, 700));
    vue.setViewport({(1 - l) / 2, (1 - h) / 2, l, h});
    fenetre.setView(vue);
}

void jouer() {
    VideoMode bureau = VideoMode::getDesktopMode();
    float zoom = std::min({1.f, bureau.width / 840.f, bureau.height / 770.f});
    RenderWindow fenetre(VideoMode(unsigned(800 * zoom), unsigned(700 * zoom)), L"Course à vélo");
    fenetre.setFramerateLimit(60);
    fenetre.setKeyRepeatEnabled(false);
    ajusterVue(fenetre);

    const auto circuits = creerCircuits();
    int numero = 0, choix = 0, selection = 0;
    Affichage affichage(fenetre, circuits);
    Partie partie(circuits[numero]);
    Ecran ecran = Ecran::Menu;
    Clock horloge;
    double cumul = 0;

    while (fenetre.isOpen()) {
        double secondes = horloge.restart().asMicroseconds() / 1000000.0;
        Event event{};
        while (fenetre.pollEvent(event)) {
            if (event.type == Event::Closed) return;
            if (event.type == Event::Resized) ajusterVue(fenetre);
            if (event.type == Event::LostFocus && ecran == Ecran::Course &&
                partie.resultat() == Etat::EnCours) ecran = Ecran::Pause;
            if (event.type != Event::KeyPressed) continue;

            Keyboard::Key touche = event.key.code;
            // Aucune seconde du menu ou de la pause ne compte pour le départ.
            if (touche == Keyboard::R || ecran == Ecran::Pause || ecran == Ecran::Menu ||
                partie.resultat() != Etat::EnCours) {
                secondes = 0;
                cumul = 0;
            }
            if (touche == Keyboard::Escape) {
                if (ecran == Ecran::Menu) return;
                ecran = Ecran::Menu;
                choix = 0;
            } else if (ecran == Ecran::Menu) {
                if (touche == Keyboard::Up) choix = (choix + 3) % 4;
                if (touche == Keyboard::Down) choix = (choix + 1) % 4;
                if (touche == Keyboard::Enter) {
                    if (choix == 0) {
                        partie = Partie(circuits[numero]);
                        ecran = Ecran::Course;
                    }
                    if (choix == 1) { selection = numero; ecran = Ecran::Circuits; }
                    if (choix == 2) ecran = Ecran::Aide;
                    if (choix == 3) return;
                }
            } else if (ecran == Ecran::Circuits) {
                if (touche == Keyboard::Up || touche == Keyboard::Down)
                    selection = (selection + 2) % 4;
                if (touche == Keyboard::Left || touche == Keyboard::Right)
                    selection += (selection % 2 == 0) ? 1 : -1;
                if (touche == Keyboard::Enter) {
                    numero = selection;
                    ecran = Ecran::Menu;
                    choix = 0;
                }
            } else if (ecran == Ecran::Course || ecran == Ecran::Pause) {
                bool fin = partie.resultat() != Etat::EnCours;
                if (touche == Keyboard::P && !fin)
                    ecran = ecran == Ecran::Pause ? Ecran::Course : Ecran::Pause;
                if (touche == Keyboard::R || (fin && touche == Keyboard::Enter)) {
                    partie = Partie(circuits[numero]);
                    ecran = Ecran::Course;
                }
            }
        }

        // De petits pas réguliers empêchent de traverser un mur en cas de baisse des FPS.
        if (ecran == Ecran::Course && partie.resultat() == Etat::EnCours) {
            cumul += secondes * FREQUENCE;
            Vector2i direction = lireDirection();
            while (cumul >= 1 && partie.resultat() == Etat::EnCours) {
                partie.avancer(direction);
                cumul -= 1;
            }
        } else cumul = 0;

        fenetre.clear(Color(13, 21, 32));
        switch (ecran) {
            case Ecran::Menu:     affichage.menu(choix, numero); break;
            case Ecran::Circuits: affichage.circuits(selection); break;
            case Ecran::Aide:     affichage.aide(); break;
            case Ecran::Course:
            case Ecran::Pause:    affichage.course(partie, numero, ecran == Ecran::Pause); break;
        }
        fenetre.display();
    }
}

int main(int argc, char** argv) {
    try {
        // Les images sont à côté du programme, quel que soit le dossier de lancement.
        namespace fs = std::filesystem;
        if (argc > 0 && !fs::exists("ressources/menu.jpg"))
            fs::current_path(fs::absolute(argv[0]).parent_path());
        jouer();
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
#ifdef _WIN32
        MessageBoxA(nullptr, erreur.what(), "Course a velo", MB_OK | MB_ICONERROR);
#endif
        return 1;
    }
}
