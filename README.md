# GameLibrary — Projet LAOA23

> Gestionnaire hiérarchique de bibliothèque de jeux vidéo
> Projet réalisé avec Qt 6 (C++17) selon l'architecture MVC

## Auteurs

- **Ibrahima DIABY**
- **Jean François Ngor SAGNE**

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
GameLibrary/
│
├── GameLibrary.pro                    ← configuration qmake
├── Doxyfile                           ← configuration Doxygen
├── README.md                          ← ce fichier
│
├── MainWindow.ui                      ← layout Qt Designer
├── GameResources.qrc                  ← déclaration des ressources
├── bibliotheque-exemple.json          ← fichier de test (~10 jeux)
│
├── icons/                             ← icônes de l'app
│   ├── app.png
│   ├── platform.svg
│   ├── game.svg
│   ├── dlc.svg
│   └── mod.svg
│
├── headers/                           ← toutes les déclarations (.h)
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
│   └── MainWindow.h
│
└── src/                               ← toutes les implémentations (.cpp)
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
    └── MainWindow.cpp
```

### Ce que le `.pro` ajoute

```qmake
INCLUDEPATH += headers
HEADERS += headers/MediaItem.h headers/Platform.h ...
SOURCES += src/main.cpp src/MediaItem.cpp ...
```

---

## Répartition du travail


### Phase 1 — Kick-off commun

**Tous les headers (.h) sont co-écrits ensemble**. Chaque header
contient uniquement :
- La déclaration de la classe
- Les attributs privés/protégés
- Les signatures publiques (méthodes, slots, signaux)
- La macro `Q_OBJECT` si applicable


À faire aussi en Phase 1 :
- Format JSON figé (noms des champs exacts)
- `GameLibrary.pro` initial avec la structure `headers/` et `src/`
- Création du dépôt Git avec branches `dev-A` et `dev-B`

---

### Lot A — Hiérarchie MediaItem + Modèle Qt + Persistance (JSON + CSV)

**Possède l'arbre complet des éléments affichables + le QAbstractItemModel + toute la persistance.**

#### `src/MediaItem.cpp`
- Constructeur minimaliste (pas d'auto-initialisation de `m_dateAjout`)
- `m_dateAjout` = date de publication, positionnée via `setDateAjout()`
  et relue depuis le JSON dans `fromJson()`
- Setters avec émission de signaux (`titreChange`, `tagsChanges`)
- `ajouterTag` / `retirerTag` avec déduplication
- Factory statique `fromJson()` : dispatch sur `obj["type"]` pour instancier
  `Platform` ou `Game`

#### `src/Platform.cpp`
- Destructeur avec `qDeleteAll(m_jeux)` (propriétaire des jeux)
- `ajouterJeu(Game*)` qui prend la propriété
- `toJson()` sérialise `fabricant` + tableau de jeux
- Utilise `metaObject()->className()` pour le champ `"type"`

#### `src/Game.cpp` — plus gros morceau métier
- Destructeur avec `qDeleteAll(m_contenus)` (propriétaire des contenus)
- Setters avec émission des signaux `statutJoueChange(bool)` et `noteChangee(double)`
- `toJson()` sérialise tous les attributs + liste polymorphe des contenus
  (appelle `c->toJson()` sur chaque, dispatch virtuel)
- `ajouterContenu(ContenuAdditionnel*)` qui prend la propriété
- Pour `predecesseur` et `successeur` : sérialisation par titre (références)

#### `src/Library.cpp` — plus gros morceau technique
- Overrides Qt : `rowCount`, `columnCount`, `data`, `setData`, `index`, `parent`, `flags`
- Astuce clé : `createIndex(row, col, item)` stocke `MediaItem*` dans `internalPointer()`
- Détermination des enfants selon le type dynamique (Platform contient Games,
  Game contient ContenuAdditionnel)
- Méthodes métier : `ajouterPlateforme`, `supprimerElement`,
  `nombreDeJeux`, `nombreDeJeuxJoues`
- Signal `libraryModified()` émis à chaque mutation

#### `src/JsonIO.cpp`
- `save()` : parcours polymorphe via `item->toJson()` + `QJsonDocument::toJson(Indented)`
- `load()` : lecture du JSON, puis appel au Factory Method. Pour chaque item racine :
  - Dispatch via `MediaItem::fromJson()` pour instancier Platform (A) ou Game (A)
  - Pour les contenus additionnels : délègue à `ContenuAdditionnel::fromJson()` (statique, écrite par B)
- **Point clé non-bloquant** : A n'a besoin que de la signature de `ContenuAdditionnel::fromJson()`
  (co-écrite en Phase 1), pas de son implémentation

#### `src/CsvExporter.cpp`
- `load()` retourne `false` (format asymétrique)
- `save()` : parcourt la Library, aplatit chaque jeu en ligne CSV
  avec `QTextStream` et séparateur `;`

#### `bibliotheque-exemple.json`
- Environ 10 jeux répartis sur 3 plateformes
- Avec DLC et mods pour démontrer le polymorphisme

#### `GameLibrary.pro`
- Base sur `CookingClock.pro` avec `INCLUDEPATH += headers` et listes `HEADERS`/`SOURCES`
  pointant vers les bons dossiers

---

### Lot B — Hiérarchie ContenuAdditionnel + Vue filtrée + GUI

**Possède l'arbre complet des contenus additionnels + toute l'interface graphique + le proxy de filtrage.**

#### `src/main.cpp`
- Basé sur celui de CookingClock
- `QApplication`, création `MainWindow`, chargement initial de `bibliotheque-exemple.json`

#### `src/ContenuAdditionnel.cpp`
- Setters avec émission de `contenuModifie()`
- **Méthode statique `fromJson()`** (Factory Method) : dispatch selon `obj["type"]`
  pour créer `DLC`, `ModGraphique` ou `ModGameplay`
- Cette méthode est appelée par A depuis `JsonIO.cpp` mais B l'écrit

#### `src/DLC.cpp`
- Setters et `ajouterPrerequis` (référence non-propriétaire)
- `toJson()` sérialise taille, prix et prérequis (par nom, référence)

#### `src/Mod.cpp`
- Setters des 3 attributs (`auteur`, `source`, `version`)
- Pas de `toJson()` (classe abstraite, délégué aux filles)

#### `src/ModGraphique.cpp` et `src/ModGameplay.cpp`
- Setters des attributs spécifiques
- `toJson()` avec appel à la version de la mère pour les champs communs

#### `src/GameFilterProxy.cpp`
- Hérite `QSortFilterProxyModel`
- Enum `Critere { Titre, Genre, Tags }` avec `Q_DECLARE_FLAGS`
- Slots `setCriteres`, `setFiltreJoue`
- Overrides `filterAcceptsRow` (combinaison des critères via ET logique)
  et `lessThan` (tri par colonne)

#### `src/MainWindow.cpp` + `MainWindow.ui`
- Basé sur le `MainWindow` de CookingClock
- Menus Fichier / Édition / Aide
- Barre d'outils : recherche + cases filtres + combo tri + case « Déjà joués uniquement »
- `QSplitter` central : `QTreeView` à gauche, panneau détails intégré à droite
- Panneau détails avec `QDataWidgetMapper` + `QValidator`
  (QIntValidator 1970–2100 pour `annee`, QDoubleValidator 0.0–10.0 pour `note`)
- Radios « Déjà joué / À jouer »
- Barre d'état avec compteurs mis à jour via `Library::libraryModified`
- Slots fichier : `onNouveau`, `onOuvrir`, `onEnregistrer`,
  `onEnregistrerSous`, `onImporter`, `onExporterTableur`

---


## Compilation

### Prérequis

- Qt 6.x (avec modules `core`, `gui`, `widgets`)
- Compilateur C++17 (gcc 9+, clang 10+, MSVC 2019+)
- Doxygen (optionnel, pour la documentation)

### Commandes

```bash
# Configuration du projet
qmake GameLibrary.pro

# Compilation (-j4 pour utiliser 4 cœurs)
make -j4

# Lancement avec le fichier d'exemple
./GameLibrary bibliotheque-exemple.json

# Génération de la documentation Doxygen
make doc
# → ouvre doc/html/index.html dans ton navigateur
```

### Sur les machines de l'école

Testé et validé sans warning (`-Wall -Wextra`) sur les machines ENSIIE
avec Qt 6 et gcc.

---

## Utilisation

### Au lancement

L'application charge automatiquement le fichier `bibliotheque-exemple.json`
s'il existe, pour que tu voies tout de suite une collection non vide.

### Navigation

- **Panneau gauche** : arbre hiérarchique de la collection
- **Panneau droit** : détails de l'élément sélectionné (éditable en direct)
- **Barre d'outils** : recherche textuelle, cases à cocher de critères,
  combo de tri, bouton « Déjà joués uniquement »
- **Barre d'état** : nombre de jeux, jeux joués, nom du fichier courant

### Opérations

| Action              | Raccourci   | Menu                        |
|---------------------|-------------|-----------------------------|
| Nouvelle collection | Ctrl+N      | Fichier > Nouveau           |
| Ouvrir              | Ctrl+O      | Fichier > Ouvrir            |
| Enregistrer         | Ctrl+S      | Fichier > Enregistrer       |
| Enregistrer sous    | Ctrl+Shift+S| Fichier > Enregistrer sous  |
| Importer            | -           | Fichier > Importer          |
| Exporter CSV        | -           | Fichier > Exporter tableur  |
| Ajouter             | Ctrl+A      | Édition > Ajouter           |
| Supprimer           | Suppr       | Édition > Supprimer         |
| Quitter             | Ctrl+Q      | Fichier > Quitter           |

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

