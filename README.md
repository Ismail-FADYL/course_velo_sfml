# Course à vélo

**60 secondes, 5 vies, 4 circuits.** Atteins le damier avant la fin du chronomètre. Une collision te coûte une vie et te ramène au départ. Le temps continue de s’écouler.

Jeu de contre-la-montre développé en **C++17** avec **SFML 2.6.2** pour le module de programmation C++.

[Visual Studio 2026](#visual-studio-2026) · [VS Code](#vs-code) · [Dépannage](#dépannage) · [Commandes](#circuits-et-commandes) · [Tests](#compilation-et-tests-avec-cmake)

<p align="center">
  <img src="docs/menu.png" width="48%" alt="Menu principal de Course à vélo">
  <img src="docs/course.png" width="48%" alt="Le serpentin avec les balles rouges et le damier d’arrivée">
</p>

## 👨‍💻 Réalisé par

| Ismail FADYL | Abdjalil TOUMI |
|:---:|:---:|
| <img src="https://avatars.githubusercontent.com/u/194432565?v=4" width="90" alt="Ismail FADYL"> | <img src="https://avatars.githubusercontent.com/u/208192009?v=4" width="90" alt="Abdjalil TOUMI"> |
| [@Ismail-FADYL](https://github.com/Ismail-FADYL) | [@AbdjalilToumi](https://github.com/AbdjalilToumi) |

## Démarrage sous Windows x64

Commence par récupérer le projet, puis suis la méthode de ton choix. Nous recommandons **Visual Studio 2026** pour une première compilation.

1. Sur GitHub, clique sur **Code → Download ZIP**, puis extrais toute l’archive. Tu peux aussi cloner le dépôt.
2. Repère le dossier qui contient [CourseVelo.sln](CourseVelo.sln), [CourseVelo.vcxproj](CourseVelo.vcxproj), [src/](src/), [SFML/](SFML/) et [ressources/](ressources/). C’est la racine du projet.
3. Vérifie que `SFML/lib/sfml-graphics-s.lib` et `ressources/menu.jpg` sont présents. Le dépôt fournit les en-têtes et les bibliothèques statiques de SFML pour MSVC x64. Les deux méthodes ci-dessous fonctionnent sans CMake.

### Visual Studio 2026

1. Installe [Visual Studio Community 2026](https://visualstudio.microsoft.com/fr/downloads/). Si Visual Studio est déjà installé, ouvre **Visual Studio Installer → Modifier**.
2. Coche **Développement Desktop en C++**. Conserve les composants obligatoires, les **outils de génération MSVC pour x64/x86 (dernière version stable)** et **un SDK Windows**. Termine l’installation.
3. Ouvre **`CourseVelo.sln`**. Dans la barre d’outils, sélectionne **Release** et **x64**.
4. Dans **Générer**, choisis **Générer la solution**. Après une génération réussie, appuie sur **Ctrl + F5** pour lancer le jeu.
5. Sélectionne **Jouer** et appuie sur **Entrée**. Pour changer de piste, ouvre **Choisir le circuit**, valide ton choix puis sélectionne **Jouer**.

> Si Visual Studio demande les outils **v143** à l’ouverture d’une ancienne copie, fais un clic droit sur la **solution** → **Recibler la solution**. Choisis **v145** pour Visual Studio 2026 et le SDK installé. Si le projet utilise déjà v145, conserve ses réglages.

### VS Code

1. Installe [VS Code](https://code.visualstudio.com/) et, pour l’aide à l’édition, l’extension [C/C++ de Microsoft](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools).
2. Si Visual Studio 2026 est configuré comme ci-dessus, ses outils sont prêts. Sinon, installe [Build Tools for Visual Studio 2026](https://visualstudio.microsoft.com/downloads/) avec **Développement Desktop en C++**, **MSVC x64/x86** et **un SDK Windows**. L’extension C/C++ seule ne contient pas le compilateur.
3. Dans VS Code, choisis **Fichier → Ouvrir le dossier** et sélectionne la racine du projet. Ouvre **Terminal → Nouveau terminal** et choisis **PowerShell**.
4. Colle ce bloc dans le terminal. Il localise MSBuild, compile le projet complet et lance le jeu si la compilation réussit.

```powershell
$vswhere = Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = if (Test-Path -LiteralPath $vswhere) {
    & $vswhere -latest -products '*' `
        -requires Microsoft.Component.MSBuild Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        -find 'MSBuild\Current\Bin\MSBuild.exe' | Select-Object -First 1
}

if (-not $msbuild) {
    Write-Error 'MSBuild ou MSVC introuvable. Vérifie les composants C++ dans Visual Studio Installer.'
} elseif (-not (Test-Path '.\CourseVelo.vcxproj')) {
    Write-Error 'Ouvre le dossier qui contient CourseVelo.vcxproj.'
} else {
    & $msbuild .\CourseVelo.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145
    if ($LASTEXITCODE -eq 0) { & .\bin\Release\CourseVelo.exe }
}
```

Le [fichier `.gitignore`](.gitignore) exclut `.vscode/`. Si **Ctrl + Maj + B** affiche « No build task to run found », utilise le bloc ci-dessus. Il fonctionne sans `tasks.json` et inclut les autres fichiers C++ ainsi que SFML.

### Relancer le jeu

Après la première compilation, ouvre **`bin\Release\CourseVelo.exe`**. Le dossier **`bin\Release\ressources`** contient les images et les polices copiées lors de la génération. Garde ce dossier à côté de l’exécutable si tu déplaces le jeu. Après une modification du code, ferme le jeu puis recompile.

## Dépannage

<details>
<summary>Le projet ne se charge pas, la compilation échoue ou le jeu ne démarre pas</summary>

| Symptôme | Solution |
| --- | --- |
| Aucun fichier `.exe` après le téléchargement | Lance la compilation. Le dépôt contient les sources et ignore les exécutables. |
| Projet « déchargé » ou bouton « Attacher… » | Dans l’Explorateur de solutions, clic droit sur **CourseVelo** → **Recharger le projet**. Si nécessaire, choisis **Définir comme projet de démarrage**. |
| `MSB8020` ou outils v143 introuvables | Dans Visual Studio 2026, recible la solution vers **v145**. Vérifie les propriétés du projet sous **Général → Ensemble d’outils de plateforme**. |
| `TRK0005`, `CL.exe` ou MSBuild introuvable | Dans Visual Studio Installer, vérifie les outils MSVC x64/x86 récents et le SDK Windows. Redémarre l’éditeur après modification. |
| `SFML/Graphics.hpp` ou `sfml-graphics-s.lib` introuvable | Vérifie les dossiers `SFML/include/` et `SFML/lib/`. Compile le projet complet avec MSVC en **x64**. |
| Image ou police introuvable | Vérifie que `ressources/` contient les cinq fichiers JPG et les deux polices TTF. Choisis **Générer → Régénérer la solution** pour les recopier. |
| `LNK1168` lors d’une nouvelle compilation | Ferme la fenêtre du jeu avant de relancer la compilation. |

</details>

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

## Compilation et tests avec CMake

Cette méthode est facultative. Exécute les commandes à la racine du projet. Le test `circuits` vérifie que les quatre arrivées sont accessibles et contrôle les collisions. Il simule aussi **100 parties par circuit** pour vérifier le chronomètre et le nombre de balles.

<details>
<summary>Windows avec Visual Studio 2026 ou 2022</summary>

Installe [CMake](https://cmake.org/download/) et vérifie sa version avec `cmake --version`. Choisis la commande de configuration qui correspond à ton installation.

**Visual Studio 2026** nécessite [CMake 4.2 ou plus récent](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html) pour ce générateur.

```powershell
cmake -S . -B build-win -G "Visual Studio 18 2026" -A x64
```

**Visual Studio 2022** avec MSVC v143 nécessite [CMake 3.21 ou plus récent](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2017%202022.html). Cette méthode génère une solution séparée à partir de `CMakeLists.txt`.

```powershell
cmake -S . -B build-win -G "Visual Studio 17 2022" -A x64
```

Après la configuration, compile, teste et lance le jeu. Si tu changes de générateur, utilise un nouveau répertoire de compilation dans toutes les commandes.

```powershell
cmake --build build-win --config Release
ctest --test-dir build-win -C Release --output-on-failure
.\build-win\Release\CourseVelo.exe
```

</details>

<details>
<summary>Linux</summary>

Installe CMake 3.16 ou plus récent, un compilateur C++17, Make et les bibliothèques de développement de **SFML 2.6.x**. Les fichiers de `SFML/lib/` sont destinés à Windows.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build
ctest --output-on-failure
./CourseVelo
```

</details>

## Ressources et crédits

- Les décors et la photo du menu proviennent du projet étudiant initial. Le cycliste est dessiné avec des formes SFML.
- [SFML 2.6.2](SFML/license.md) est une bibliothèque de Laurent Gomila. Les fichiers Windows proviennent de la [distribution VC17 x64](https://www.sfml-dev.org/files/SFML-2.6.2-windows-vc17-64-bit.zip).
- Les polices [Barlow Condensed](licences/barlow-condensed.txt) et [Lato](licences/lato.txt) sont distribuées sous licence SIL Open Font License.
- Portions of this software are copyright © 1996–2024 The FreeType Project (www.freetype.org). All rights reserved. [Notice FreeType](licences/FreeType.txt).
