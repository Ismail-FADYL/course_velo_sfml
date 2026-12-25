#include "Partie.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

void verifier(bool condition, const char* erreur) {
    if (!condition) throw std::runtime_error(erreur);
}

// Ce pilote actionne uniquement les flèches. Il suit les pointillés sans se téléporter.
bool parcourir(const Circuit& circuit, int attente) {
    Partie p(circuit);
    for (int i = 0; i < attente; ++i) p.avancer({0, 0});
    for (sf::Vector2f cible : circuit.trajet) {
        while (p.resultat() == Etat::EnCours) {
            sf::Vector2f d = cible - p.cycliste().position();
            sf::Vector2i touche;
            if (std::abs(d.x) > 1) touche.x = d.x > 0 ? 1 : -1;
            else if (std::abs(d.y) > 1) touche.y = d.y > 0 ? 1 : -1;
            else break;
            p.avancer(touche);
            if (p.viesRestantes() != VIES) return false;
        }
    }
    if (p.resultat() != Etat::Victoire) return false;
    std::cout << circuit.nom << " : victoire en " << p.temps()
              << " (attente initiale de " << attente << " pas)\n";
    return true;
}

void tester(const Circuit& circuit) {
    bool gagne = false;
    // Un léger décalage permet d'éviter les balles sans modifier leur trajectoire.
    for (int attente = 0; attente < FREQUENCE * 12 && !gagne; attente += 3)
        gagne = parcourir(circuit, attente);
    verifier(gagne, "Arrivee inaccessible");

    Partie chocs(circuit);
    for (int i = 0; i < 10 * FREQUENCE; ++i) chocs.avancer({-1, 0});
    verifier(chocs.resultat() == Etat::Chocs && chocs.viesRestantes() == 0,
             "La cinquieme collision doit terminer la partie");

    const auto nbMurs = circuit.murs.size();
    const auto nbPoints = circuit.trajet.size();
    std::size_t pic = 0;
    for (int repetition = 0; repetition < 100; ++repetition) {
        Partie p(circuit);
        const auto capacite = p.obstacles().capacity();
        for (int i = 0; i < FREQUENCE * DUREE; ++i) {
            verifier(p.resultat() == Etat::EnCours, "Fin prematuree");
            p.avancer({0, 0});
            if (p.obstacles().size() > pic) pic = p.obstacles().size();
            verifier(p.obstacles().capacity() == capacite, "Reallocation des balles");
        }
        verifier(p.resultat() == Etat::TempsEcoule, "Chrono incorrect");
        p.avancer({1, 0});
        verifier(p.temps().reste() == 0 && p.viesRestantes() == VIES, "Etat final instable");
        verifier(circuit.murs.size() == nbMurs && circuit.trajet.size() == nbPoints,
                 "Modification du circuit");
    }
    verifier(pic == (circuit.avecBalles ? 6u : 0u), "Nombre de balles inattendu");
    std::cout << "100 parties, " << nbMurs << " murs, pic de " << pic << " balles.\n";
}

int main() {
    try {
        const auto circuits = creerCircuits();
        for (const Circuit& c : circuits) tester(c);
        Partie p(circuits[0]);
        for (int i = 0; i < 32; ++i) p.avancer({1, 0});
        for (int i = 0; i < 780; ++i) p.avancer({0, 0});
        verifier(p.viesRestantes() == 4, "Une balle doit enlever une vie");
        verifier(p.cycliste().position() == sf::Vector2f(60, 60), "Retour au depart");
        std::cout << "Tous les tests sont passes.\n";
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }
}
