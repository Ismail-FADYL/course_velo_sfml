# Course à vélo

## 👨‍💻 Réalisé par

| Ismail FADYL | Abdjalil TOUMI |
|:---:|:---:|
| <img src="https://avatars.githubusercontent.com/u/194432565?v=4" width="90"> | <img src="https://avatars.githubusercontent.com/u/208192009?v=4" width="90"> |
| [@Ismail-FADYL](https://github.com/Ismail-FADYL) | [@AbdjalilToumi](https://github.com/AbdjalilToumi) |

Jeu de course contre la montre en **C++17** avec **SFML 2.6.2**, réalisé dans le cadre du module de programmation C++.

Tu as **60 secondes et 5 vies** pour atteindre le damier. Chaque collision te ramène au départ et te coûte une vie. Le chronomètre continue de tourner.

<p align="center">
  <img src="docs/menu.png" width="48%" alt="Menu principal de Course à vélo">
  <img src="docs/course.png" width="48%" alt="Le serpentin avec les balles rouges et le damier d’arrivée">
</p>

## Lancer le jeu avec Visual Studio 2022

1. Installe la charge de travail **Développement Desktop en C++**, avec MSVC v143 et un SDK Windows 10 ou 11.
2. Clone le dépôt ou extrais son archive, puis ouvre [CourseVelo.sln](CourseVelo.sln).
3. Choisis **Release** et **x64**, puis appuie sur **Ctrl + F5**.
4. Dans le menu, sélectionne **Jouer** ou **Choisir le circuit**, puis valide avec **Entrée**.

Le dossier [SFML](SFML/) contient les en-têtes et les bibliothèques statiques pour Visual Studio 2022 x64. La compilation crée `bin/Release/CourseVelo.exe` et copie le dossier `ressources/` à côté de l’exécutable. Garde les deux ensemble si tu déplaces le jeu.

## Circuits et commandes

Les circuits **Les lacets** et **Le miroir** permettent de s’entraîner entre les murs. **Le serpentin** et **Le grand tour** ajoutent des balles rouges mobiles. Les pointillés suggèrent un chemin vers l’arrivée.

<details>
<summary>Voir les quatre tracés</summary>

![Sélection des quatre circuits](docs/circuits.png)

</details>

| Touche | Action |
| --- | --- |
| Flèches | Diriger le vélo ou naviguer dans le menu. Deux flèches permettent une diagonale. |
| Entrée | Valider un choix ou rejouer après la fin. |
| P | Mettre en pause ou reprendre. |
| R | Recommencer le circuit avec cinq vies et 60 secondes. |
| Échap | Revenir au menu ou quitter depuis le menu principal. |

## Organisation du code

| Fichier | Rôle |
| --- | --- |
| [main.cpp](src/main.cpp) | Ouvre la fenêtre, lit les touches et gère les écrans. |
| [Circuit.cpp](src/Circuit.cpp) | Définit les murs, les trajets et les arrivées des quatre circuits. |
| [Partie.cpp](src/Partie.cpp) | Gère les déplacements, les collisions, le temps et les vies. |
| [Affichage.cpp](src/Affichage.cpp) | Prépare les décors et affiche les menus, le cycliste et les obstacles. |
| [tests.cpp](tests/tests.cpp) | Vérifie les règles du jeu sans ouvrir de fenêtre. |

### Comment le ralentissement a été corrigé

Dans la première version, le jeu ajoutait de nouvelles copies des murs à chaque image. Sur le premier circuit, cela représentait jusqu’à 32 400 rectangles en une minute à 60 images par seconde.

Le jeu crée maintenant les quatre circuits au démarrage. Chaque décor est dessiné une seule fois dans une texture SFML réutilisée à chaque image. Le premier circuit conserve ses neuf murs et les balles quittant l’écran sont retirées du vecteur. Les déplacements sont calculés à 120 pas par seconde, indépendamment du rythme d’affichage.

<details>
<summary>Notions de C++ mises en pratique dans les neuf TP</summary>

| TP | Notion | Exemple dans le projet |
| --- | --- | --- |
| 1 | Conditions et boucles | Boucle de jeu et sélection des écrans avec `switch`. |
| 2 | Chaînes de caractères | Noms des circuits et affichage du temps. |
| 3 | Fonctions et pointeurs | `const Circuit* piste` donne accès au circuit sélectionné. |
| 4 | Tableaux et STL | `std::array` pour les circuits et `std::vector` pour les balles. |
| 5 | Classes et objets | `Cycliste`, `Balle`, `Partie` et `Affichage`. |
| 6 | Constructeurs et destructeurs | Le constructeur de `Partie` réserve six places. Le destructeur du vecteur libère sa mémoire. |
| 7 | Agrégation | Une partie utilise un circuit qui existe indépendamment d’elle. |
| 8 | Fonction amie et surcharge | `operator<<` met en forme le temps du `Chrono`. |
| 9 | Patrons et héritage | `Cycliste` et `Balle` héritent de `Disque`. Le patron `touche<T>` teste les collections. |

</details>

## Compiler et tester avec CMake

Les commandes se lancent à la racine du dépôt avec CMake 3.16 ou une version ultérieure. Les tests simulent **100 parties par circuit**, contrôlent la durée et les collisions, vérifient que le nombre d’obstacles reste limité et parcourent les quatre tracés jusqu’à la victoire.

### Windows avec Visual Studio 2022

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
.\Release\CourseVelo.exe
```

### Linux

Installe un compilateur C++17, Make et les bibliothèques de développement de **SFML 2.6.x**. Les fichiers du dossier `SFML/` sont destinés à Windows.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build
ctest --output-on-failure
./CourseVelo
```

## Ressources et crédits

- Les décors et la photo du menu proviennent du projet étudiant initial. Le cycliste est dessiné avec des formes SFML.
- [SFML 2.6.2](SFML/license.md) est une bibliothèque de Laurent Gomila. Les fichiers Windows proviennent de la [distribution VC17 x64](https://www.sfml-dev.org/files/SFML-2.6.2-windows-vc17-64-bit.zip).
- Les polices [Barlow Condensed](licences/barlow-condensed.txt) et [Lato](licences/lato.txt) sont distribuées sous licence SIL Open Font License.
- Portions of this software are copyright © 1996–2024 The FreeType Project (www.freetype.org). All rights reserved. [Notice FreeType](licences/FreeType.txt).
