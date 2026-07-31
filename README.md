# POULER ENGINE V2

[🇫🇷 Français](#-pouler-engine-v2--français) | [🇬🇧 English](#-pouler-engine-v2--english)

---

## 🇫🇷 POULER ENGINE V2 — Français

> **POULER ENGINE V2** est un moteur de jeu 3D en raycasting (façon Wolfenstein 3D) développé en C++17 avec la bibliothèque SFML 3. Il intègre la gestion dynamique de cartes personnalisées au format `.wac`, un rendu pseudo-3D par raycasting, un système de menus, la redefinition des touches et la gestion audio.

---

### 📋 Prérequis

Pour compiler et exécuter le projet, vous devez disposer des éléments suivants :

- **Langage / Compilateur** : C++17 ou supérieur (`g++`, `clang++`)
- **Système de build** : CMake (>= 3.23) et `make` (ou `ninja`)
- **Bibliothèque graphique & audio** : [SFML 3](https://www.sfml-dev.org/) (modules : `Graphics`, `Window`, `System`, `Audio`)
- **Outils optionnels (qualité & formatage)** : `clang-format` et `cppcheck`

---

### 🛠️ Installation & Compilation

#### Option 1 : Via le script `launcher` (Recommandé)

Un script `launcher` est fourni à la racine pour simplifier la gestion et la compilation du projet :

```bash
# Compilation complète
./launcher

# Nettoyage des fichiers objets temporaires
./launcher clean

# Nettoyage complet (supprime l'exécutable, Makefile et le cache CMake)
./launcher fclean

# Recompilation complète
./launcher re

# Formater le code source avec clang-format
./launcher format

# Analyse statique et vérification de conformité du code
./launcher check
```

#### Option 2 : Compilation manuelle via CMake

```bash
# Configuration des fichiers de build CMake
cmake -B build -S .

# Compilation de l'exécutable
cmake --build build
```

L'exécutable généré est nommé `poulerEngine`.

---

### 🚀 Utilisation

Pour lancer le moteur, exécutez le fichier binaire `poulerEngine` :

```bash
./poulerEngine [options] [chemin_vers_carte.wac]
```

#### Options en ligne de commande

| Option | Description |
| --- | --- |
| `-h`, `--help` | Affiche le message d'aide de la commande et quitte. |
| `-d`, `--debug` | Active le mode débogage (journalisation des données de cartes, joueur, armes et FPS dans la console). |
| `[chemin]` | Chemin relatif vers la carte `.wac` à charger (valeur par défaut : `maps/example.wac`). |

**Exemples :**

```bash
# Démarrer le jeu avec la carte par défaut
./poulerEngine

# Démarrer une carte spécifique avec les messages de debug
./poulerEngine -d maps/example.wac
```

---

### 🎮 Contrôles du jeu

Les raccourcis claviers et boutons souris sont configurables via l'interface du jeu et automatiquement enregistrés dans le fichier `binds.cfg`.

#### Navigation dans les menus
- **Flèches directionnelles (`Haut` / `Bas` / `Gauche` / `Droite`)** : Sélection dans les menus, choix d'armes et de niveaux.
- **Entrée** : Valider la sélection / Lancer le jeu.
- **Échap (Escape)** : Retour au menu précédent / Quitter.
- **F3** : Afficher / masquer les FPS.
- **F11** : Basculer le mode Plein écran / Fenêtré.

#### Contrôles en jeu (Configuration par défaut)
- **Avancer** : `Z`
- **Reculer** : `S`
- **Déplacement gauche (Strafe)** : `Q`
- **Déplacement droite (Strafe)** : `D`
- **S'accroupir** : `Ctrl Gauche`
- **Pencher à gauche** : `A`
- **Pencher à droite** : `E`
- **Sprint** : `Maj Gauche` (Shift)
- **Tirer** : `Espace` ou `Clic gauche`
- **Viser** : `Clic droit`
- **Vérifier les munitions** : `R`
- **Arme suivante / précédente** : `E` / `A`
- **Changement rapide d'arme** : Molette de la souris

---

### 🗺️ Format des cartes (`.wac`)

Les données du jeu et des niveaux sont définies dans des fichiers `.wac`. Un fichier `.wac` se compose de blocs délimités par des entêtes `#nom_de_section:` et contenant des paires de clé/valeur au format `:cle:valeur:`.

#### Structure d'un fichier `.wac`

Fichier de référence : [`maps/example.wac`](maps/example.wac).

- **`#program:`** : Titre de l'application (`:name:`) et chemin vers l'icône (`:icon:`).
- **`#menu:`** : Arrière-plans des menus (`:background:`, `:options:`, etc.), polices de caractères (`:menu_font:`, etc.), couleurs des textes et pistes audio (`:music:`, etc.).
- **`#menu_button:`** : Propriétés des boutons du menu principal (coordonnées `:x:`, `:y:`, taille, texte, couleur et identifiant `:id:`).
- **`#weapon:`** : Paramètres d'armes (nom, dégâts, munitions, spritesheets d'animation, sons d'action).
- **`#enemy:`** : Caractéristiques des ennemis (points de vie, dégâts, symbole carte `:char:`, sprites et délais de rechargement).
- **`#map:`** : Définition d'un niveau (nom, grille ASCII, grille de heatmap et musique).
- **`#player:`** : Propriétés du joueur (points de vie, vitesse de déplacement, stamina, vitesse de sprint, limite d'armes portées).
- **`#interface_item:` & `#head:`** : Configuration des éléments de l'interface utilisateur HUD et portrait animé de santé.

#### Grille de carte ASCII (`#map:`)

La disposition géométrique d'un niveau est représentée sous forme de grille ASCII comprise entre `:content:` et `:end:` :

```text
#map:
:name:Nuggetisassion - Offensive Generale:
:id:1:
:type:1:
:content:
WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW
W      1      W                                             W
W             W                                             W
W  S          W                                             W
W             W                   c                         W
W             W      c                                      W
W             W                                             W
WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW:
:end:
:heatmap:
0000000000000000000000000000000000000000000000000000000000000
...
:end:
:music:assets/sounds/menu.ogg:
```

##### Symboles de la grille :
- `W` : Mur plein (génère les colonnes 3D du raycaster).
- `S` : Emplacement de départ (Spawn) du joueur.
- `1` : Porte ou élément spécial de carte.
- `c` : Position d'un ennemi (correspond au caractère défini par `:char:c:` dans la section `#enemy:`).
- ` ` (Espace) : Case vide traversable.

---

### 🛠️ Comment créer sa propre carte

1. Ouvrez ou créez un fichier `.wac` dans le dossier `maps/` (par exemple `maps/ma_carte.wac`) en vous inspirant de [`maps/example.wac`](maps/example.wac).
2. Ajoutez un bloc `#map:` avec le nom de votre niveau (`:name:`), votre grille ASCII entre `:content:` et `:end:`, et votre heatmap entre `:heatmap:` et `:end:`.
3. Assurez-vous de bien fermer les contours de votre carte avec des murs (`W`) et d'y positionner au moins un point d'apparition pour le joueur (`S`).
4. Lancez le jeu en lui spécifiant le chemin de votre carte :
   ```bash
   ./poulerEngine maps/ma_carte.wac
   ```

---

### ⚠️ Limitations connues & Développement

Le moteur prend actuellement en charge le rendu pseudo-3D en raycasting, la gestion des fenêtres et résolutions, la sélection des armes/niveaux, la redefinition des contrôles et la lecture audio. Les fonctionnalités suivantes restent identifiées dans le code comme en cours d'intégration dans la boucle de rendu du jeu :
- Rendu 3D dynamique des sprites d'ennemis (`#enemy`).
- Affichage 2D du HUD dynamique (`#interface_item` et portrait `#head`).

---

### 🤝 Contribution

Pour toute contribution au code source, veillez à exécuter l'outil de contrôle de qualité avant d'envoyer des modifications :

```bash
./launcher check
```

---

### 📜 Licence

Ce projet est sous licence MIT. Pour plus d'informations, veuillez consulter le fichier [LICENSE](LICENSE).

---
---

## 🇬🇧 POULER ENGINE V2 — English

> **POULER ENGINE V2** is a 3D raycasting game engine (Wolfenstein 3D style) developed in C++17 using the SFML 3 library. It features dynamic custom map loading via the `.wac` format, pseudo-3D raycasting rendering, a menu system, key rebinding, and audio management.

---

### 📋 Prerequisites

To compile and run the project, ensure you have the following installed:

- **Language / Compiler**: C++17 or higher (`g++`, `clang++`)
- **Build System**: CMake (>= 3.23) and `make` (or `ninja`)
- **Graphics & Audio Library**: [SFML 3](https://www.sfml-dev.org/) (modules: `Graphics`, `Window`, `System`, `Audio`)
- **Optional Tools (quality & formatting)**: `clang-format` and `cppcheck`

---

### 🛠️ Installation & Building

#### Option 1: Via the `launcher` script (Recommended)

A helper `launcher` script is provided in the repository root to simplify build and management commands:

```bash
# Full build
./launcher

# Clean temporary object files
./launcher clean

# Full clean (removes executable, Makefile, and CMake cache)
./launcher fclean

# Rebuild from scratch
./launcher re

# Format source code with clang-format
./launcher format

# Static analysis and code compliance check
./launcher check
```

#### Option 2: Manual compilation via CMake

```bash
# Generate CMake build files
cmake -B build -S .

# Build the binary
cmake --build build
```

The resulting executable is named `poulerEngine`.

---

### 🚀 Usage

Run the `poulerEngine` binary to start the engine:

```bash
./poulerEngine [options] [path_to_map.wac]
```

#### Command-line options

| Option | Description |
| --- | --- |
| `-h`, `--help` | Display command help message and exit. |
| `-d`, `--debug` | Enable debug mode (logs map, player, weapons, and FPS data to console). |
| `[path]` | Relative path to the `.wac` map to load (default: `maps/example.wac`). |

**Examples:**

```bash
# Start the game with the default map
./poulerEngine

# Start a specific map with debug output enabled
./poulerEngine -d maps/example.wac
```

---

### 🎮 Game Controls

Keybindings and mouse buttons can be reconfigured through the in-game options menu and are saved automatically to `binds.cfg`.

#### Menu Navigation
- **Arrow Keys (`Up` / `Down` / `Left` / `Right`)**: Navigate menus, select weapons and levels.
- **Enter**: Confirm selection / Start game.
- **Escape**: Go back to previous menu / Quit.
- **F3**: Toggle FPS display overlay.
- **F11**: Toggle Fullscreen / Windowed mode.

#### In-Game Controls (Default Layout)
- **Move Forward**: `Z`
- **Move Backward**: `S`
- **Strafe Left**: `Q`
- **Strafe Right**: `D`
- **Crouch**: `Left Ctrl`
- **Lean Left**: `A`
- **Lean Right**: `E`
- **Sprint**: `Left Shift`
- **Shoot**: `Space` or `Left Click`
- **Aim**: `Right Click`
- **Check Ammo**: `R`
- **Next / Previous Weapon**: `E` / `A`
- **Quick Weapon Switch**: Mouse Wheel

---

### 🗺️ Map Format (`.wac`)

Game and level data are defined in `.wac` files. A `.wac` file consists of blocks marked by `#section_name:` headers containing key-value pairs formatted as `:key:value:`.

#### Structure of a `.wac` file

Reference file: [`maps/example.wac`](maps/example.wac).

- **`#program:`**: App title (`:name:`) and icon path (`:icon:`).
- **`#menu:`**: Menu backgrounds (`:background:`, `:options:`, etc.), fonts (`:menu_font:`, etc.), text colors, and audio tracks (`:music:`, etc.).
- **`#menu_button:`**: Properties for main menu buttons (`:x:`, `:y:` coordinates, size, label text, color, and `:id:`).
- **`#weapon:`**: Weapon parameters (name, damage, ammo, animation spritesheets, action sound effects).
- **`#enemy:`**: Enemy characteristics (health points, damage, map symbol `:char:`, sprites, and cooldown delays).
- **`#map:`**: Level definition (name, ASCII grid, heatmap grid, and background music).
- **`#player:`**: Player properties (health, movement speed, stamina, sprint speed, weapon inventory limit).
- **`#interface_item:` & `#head:`**: HUD layout elements configuration and animated health portrait.

#### ASCII Map Grid (`#map:`)

The geometric layout of a level is defined as an ASCII grid between `:content:` and `:end:`:

```text
#map:
:name:Nuggetisassion - Offensive Generale:
:id:1:
:type:1:
:content:
WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW
W      1      W                                             W
W             W                                             W
W  S          W                                             W
W             W                   c                         W
W             W      c                                      W
W             W                                             W
WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW:
:end:
:heatmap:
0000000000000000000000000000000000000000000000000000000000000
...
:end:
:music:assets/sounds/menu.ogg:
```

##### Grid Symbols:
- `W`: Solid wall (generates 3D columns in the raycaster).
- `S`: Player spawn position.
- `1`: Door or special interactive map element.
- `c`: Enemy spawn position (matches the character defined by `:char:c:` in section `#enemy:`).
- ` `: Walkable empty tile.

---

### 🛠️ How to Create Your Own Map

1. Create or open a `.wac` file in the `maps/` directory (e.g. `maps/my_map.wac`) using [`maps/example.wac`](maps/example.wac) as a template.
2. Add a `#map:` block with your level name (`:name:`), your ASCII grid between `:content:` and `:end:`, and your heatmap between `:heatmap:` and `:end:`.
3. Ensure the outer boundaries of your map are closed with wall tiles (`W`) and contain at least one player spawn point (`S`).
4. Launch the game passing your map path:
   ```bash
   ./poulerEngine maps/my_map.wac
   ```

---

### ⚠️ Known Limitations & Development

The engine currently supports pseudo-3D raycast rendering, window and resolution management, weapon/level selection, key rebinding, and audio playback. The following features are currently marked in the codebase as pending full integration into the render loop:
- Dynamic 3D sprite rendering for enemies (`#enemy`).
- Dynamic 2D HUD display (`#interface_item` and health portrait `#head`).

---

### 🤝 Contributing

Before contributing changes to the source code, please run the code quality verification tool:

```bash
./launcher check
```

---

### 📜 License

This project is licensed under the MIT License. For details, see the [LICENSE](LICENSE) file.
