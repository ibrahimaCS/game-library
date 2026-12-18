# GameLibrary — Projet LAOA23

> Gestionnaire hiérarchique de bibliothèque de jeux vidéo
> Projet réalisé avec Qt 6 (C++17) selon l'architecture MVC

## Auteurs

- **[Ibrahima DIABY](https://github.com/ibrahimaCS)**
- **[Jean François Ngor SAGNE](https://github.com/sagnefrancois9-crypto)**

---

## Description

GameLibrary est une application de bureau multiplateforme développée avec l'API Qt
(C++) selon le paradigme **Modèle / Vue / Contrôleur** imposé par Qt.

L'application permet de gérer une collection personnelle de jeux vidéo organisée
hiérarchiquement par plateformes (PC, PlayStation 5, Nintendo Switch...), chaque
jeu pouvant être enrichi de contenus additionnels polymorphes :

- **DLC** payants officiels
- **Mods** communautaires (graphiques ou gameplay)

Chaque jeu peut également référencer un prédécesseur et un successeur dans sa
série (association réflexive `Game → Game`).

---

## Structure du projet

```
game-library/
│
├── game-library.pro              ← configuration qmake
├── Doxyfile                      ← configuration Doxygen
├── README.md                     ← ce fichier
│
├── mainwindow.ui                 ← layout Qt Designer
├── GameResources.qrc             ← déclaration des ressources
├── bibliotheque-exemple.json     ← fichier de test
├── game-library_fr_FR.ts         ← fichier de traduction
│
├── icons/                        ← icônes de l'app
│   ├── app.png
│   ├── platform.svg
│   ├── game.svg
│   ├── dlc.svg
│   └── mod.svg
│
├── headers/                      ← toutes les déclarations (.h)
│   ├── MediaItem.h
│   ├── Platform.h
│   ├── Game.h
│   ├── ContenuAdditionnel.h
│   ├── DLC.h
│   ├── Mod.h
│   ├── ModGraphique.h
│   ├── ModGameplay.h
│   ├── Library.h
│   ├── GameFilterProxy.h
│   ├── LibraryIO.h
│   ├── JsonIO.h
│   ├── CsvExporter.h
│   └── mainwindow.h
│
└── src/                          ← toutes les implémentations (.cpp)
    ├── main.cpp
    ├── MediaItem.cpp
    ├── Platform.cpp
    ├── Game.cpp
    ├── ContenuAdditionnel.cpp
    ├── DLC.cpp
    ├── Mod.cpp
    ├── ModGraphique.cpp
    ├── ModGameplay.cpp
    ├── Library.cpp
    ├── GameFilterProxy.cpp
    ├── JsonIO.cpp
    ├── CsvExporter.cpp
    └── mainwindow.cpp
```

---

## Compilation

### Prérequis

- Qt 6.x (modules `core`, `gui`, `widgets`)
- Compilateur C++17 (gcc 11+, clang 13+, MSVC 2019+)
- Doxygen (optionnel, pour générer la documentation)
- Graphviz (optionnel, pour les diagrammes UML dans la doc)

### Commandes

```bash
# Depuis la racine du projet
mkdir -p build && cd build

# Configuration du projet
qmake6 ../game-library.pro

# Compilation (-j4 pour utiliser 4 cœurs)
make -j4

# Lancement avec un fichier JSON passé en argument
./game-library ../bibliotheque-exemple.json

# Ou simplement (QSettings restaure le dernier fichier ouvert)
./game-library
```

### Sur les machines de l'école

Testé et validé sans warning (`-Wall -Wextra`) avec Qt 6.4.2 et gcc 13
sous Debian/Ubuntu.

---

## Documentation Doxygen

La documentation n'est pas livrée avec les sources (elle est regénérable).
Pour la produire :

```bash
# Depuis la racine du projet
doxygen Doxyfile

# Ou via le Makefile si tu as deja fait qmake6
cd build && make doc

# Ouverture
xdg-open doc/html/index.html
```

Le Doxyfile est déjà configuré (`PROJECT_NAME`, `INPUT`, `EXTRACT_ALL`,
`HAVE_DOT`, `UML_LOOK`...) pour parcourir `headers/` et `src/` et générer
les diagrammes UML automatiques via Graphviz.

---

## Utilisation

### Au lancement

L'application accepte un fichier JSON en argument de ligne de commande.
Sans argument, elle restaure la dernière session via `QSettings`, et à
défaut charge `bibliotheque-exemple.json` s'il existe à côté de l'exécutable.

### Navigation

- **Panneau gauche** : arbre hiérarchique de la collection
- **Panneau droit** : détails de l'élément sélectionné (éditable en direct)
- **Barre d'outils** : recherche textuelle, cases à cocher de critères,
  combo de tri, bouton « Déjà joués uniquement »
- **Barre d'état** : nombre de jeux, jeux joués, nom du fichier courant

### Opérations

| Action              | Raccourci     | Menu                        |
|---------------------|---------------|-----------------------------|
| Nouvelle collection | Ctrl+N        | Fichier > Nouveau           |
| Ouvrir              | Ctrl+O        | Fichier > Ouvrir            |
| Enregistrer         | Ctrl+S        | Fichier > Enregistrer       |
| Enregistrer sous    | Ctrl+Shift+S  | Fichier > Enregistrer sous  |
| Importer            | -             | Fichier > Importer          |
| Exporter CSV        | -             | Fichier > Exporter tableur  |
| Ajouter             | Ctrl+A        | Édition > Ajouter           |
| Supprimer           | Suppr         | Édition > Supprimer         |
| À propos            | -             | Aide > À propos             |
| Quitter             | Ctrl+Q        | Fichier > Quitter           |

---

## Architecture — rappel des design patterns

1. **MVC** imposé par Qt (Model / View / Delegate)
2. **Composite** : arbre polymorphe Library → MediaItem → Game → ContenuAdditionnel
3. **Strategy** : hiérarchie LibraryIO avec JsonIO + CsvExporter
4. **Factory Method** : `MediaItem::fromJson()` et `ContenuAdditionnel::fromJson()`
5. **Observer** : signaux/slots Qt
6. **Template Method** : surcharge de QAbstractItemModel
7. **Proxy** : GameFilterProxy enveloppe Library

---

## Licence

Projet académique ENSIIE — Promotion 2026.
Code produit dans le cadre du cours LAOA23.
