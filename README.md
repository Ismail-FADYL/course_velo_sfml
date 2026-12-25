# Course à vélo

Jeu de contre-la-montre en **C++17** avec **SFML 2.6.2**. Tu as **60 secondes et 5 vies** pour atteindre le damier. Chaque collision te ramène au départ.

<p align="center">
  <img src="docs/menu.png" width="48%" alt="Menu principal de Course à vélo">
  <img src="docs/course.png" width="48%" alt="Le serpentin avec les balles rouges et le damier d’arrivée">
</p>

## 👨‍💻 Réalisé par

| Ismail FADYL | Abdjalil TOUMI |
|:---:|:---:|
| <img src="https://avatars.githubusercontent.com/u/194432565?v=4" width="90" alt="Ismail FADYL"> | <img src="https://avatars.githubusercontent.com/u/208192009?v=4" width="90" alt="Abdjalil TOUMI"> |
| [@Ismail-FADYL](https://github.com/Ismail-FADYL) | [@AbdjalilToumi](https://github.com/AbdjalilToumi) |

## Lancer le jeu sous Windows

Télécharge le projet avec **Code → Download ZIP**, puis décompresse l’archive. Le projet inclut déjà SFML. Choisis une des deux méthodes.

### Visual Studio 2026 (recommandé)

1. Dans [Visual Studio Installer](https://visualstudio.microsoft.com/fr/downloads/), coche **Développement Desktop en C++** avec **MSVC x64/x86** (dernière version) et un **SDK Windows**.
2. Ouvre **`CourseVelo.sln`** dans Visual Studio.
3. Sélectionne **Release** et **x64**, puis appuie sur **Ctrl + F5**.

> Si Visual Studio demande `v143`, fais un clic droit sur la solution → **Recibler la solution** → **v145**.

### VS Code

Si tu as déjà installé les outils C++ de Visual Studio 2026, passe à l’étape 1. Sinon, installe [Build Tools 2026](https://visualstudio.microsoft.com/downloads/) avec les composants indiqués ci-dessus.

1. Installe [VS Code](https://code.visualstudio.com/) si nécessaire, puis ferme toutes ses fenêtres.
2. Dans **Démarrer**, cherche **Developer Command Prompt for VS 2026**. Ouvre-le et tape `code` puis **Entrée** pour lancer VS Code avec les outils C++.
3. Dans VS Code, choisis **Fichier → Ouvrir le dossier** et sélectionne le dossier qui contient `CourseVelo.sln`.
4. Ouvre **Terminal → Nouveau terminal**. Exécute la première ligne pour compiler. Si la compilation réussit, lance la seconde pour jouer.

```powershell
msbuild CourseVelo.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145
.\bin\Release\CourseVelo.exe
```

**Pour rejouer**, ouvre directement `bin\Release\CourseVelo.exe`. Garde le dossier `ressources` à côté de l’exécutable.

## Commandes du jeu

| Touche | Action |
| --- | --- |
| Flèches | Diriger le vélo ou naviguer dans le menu |
| Entrée | Valider ou rejouer |
| P | Mettre en pause ou reprendre |
| R | Recommencer le circuit |
| Échap | Revenir au menu ou quitter |

<details>
<summary>Voir les quatre circuits</summary>

![Les quatre circuits](docs/circuits.png)

</details>

<details>
<summary>Code et notions des neuf TP de programmation C++</summary>

[Menu et commandes](src/main.cpp) · [Circuits](src/Circuit.cpp) · [Règles du jeu](src/Partie.cpp) · [Affichage](src/Affichage.cpp) · [Tests](tests/tests.cpp)

Le jeu prépare les décors une seule fois et retire les balles sorties de l’écran pour éviter les ralentissements.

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

<details>
<summary>Ressources et crédits</summary>

- Les décors et la photo du menu proviennent du projet étudiant initial. Le cycliste est dessiné avec des formes SFML.
- [SFML 2.6.2](SFML/license.md) est une bibliothèque de Laurent Gomila. Les fichiers Windows proviennent de la [distribution VC17 x64](https://www.sfml-dev.org/files/SFML-2.6.2-windows-vc17-64-bit.zip).
- Les polices [Barlow Condensed](licences/barlow-condensed.txt) et [Lato](licences/lato.txt) sont distribuées sous licence SIL Open Font License.
- Portions of this software are copyright © 1996–2024 The FreeType Project (www.freetype.org). All rights reserved. [Notice FreeType](licences/FreeType.txt).

</details>
