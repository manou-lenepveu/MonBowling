# MonBowling : Simulation de Jeu de Bowling 3D
## Rapport Technique

**Auteur :** [Votre Nom]
**Date :** 11 Décembre 2025
**Cours/Institution :** [Votre Institution]
**Dépôt du Projet :** MonBowling

---

## Table des Matières

1. [Résumé](#résumé)
2. [Introduction](#introduction)
3. [Méthodes et Matériels](#méthodes-et-matériels)
4. [Résultats](#résultats)
5. [Discussion et Conclusion](#discussion-et-conclusion)
6. [Références](#références)
7. [Annexes](#annexes)

---

## Résumé

MonBowling est une simulation de jeu de bowling en 3D développée en C++ qui démontre l'intégration de technologies avancées de développement de jeux. Le projet implémente une simulation physique réaliste utilisant Bullet Physics, un rendu 3D de haute qualité avec OGRE3D, une interface utilisateur graphique interactive avec MyGUI, et un système audio immersif avec FMOD. Le système comprend un mécanisme complet d'authentification des utilisateurs, un comptage de score précis suivant les règles officielles du bowling, un suivi des statistiques des joueurs et un système de classement. L'architecture utilise des patrons de conception orientés objet, notamment Singleton et Fabrique, organisés en composants modulaires pour la maintenabilité et l'extensibilité. L'implémentation réussit à produire une physique de balle réaliste avec des mécaniques d'effet (spin), une détection précise des collisions de quilles et un suivi de caméra fluide et adaptatif. Ce rapport présente l'approche technique, les décisions architecturales, les détails d'implémentation et l'évaluation du projet MonBowling.

---

## Introduction

### Contexte

Le bowling est un sport récréatif populaire qui a été transposé avec succès en simulations numériques depuis des décennies. Les jeux de bowling 3D modernes nécessitent des moteurs physiques sophistiqués pour simuler le mouvement réaliste de la boule, les interactions avec les quilles et les mécaniques de score. Le défi réside dans l'intégration de multiples systèmes complexes — rendu graphique, simulation physique, interface utilisateur, gestion audio et contrôle de l'état du jeu — dans une application cohérente et performante.

### Objectifs du Projet

Les objectifs principaux du projet MonBowling sont :

1.  **Simulation Physique Réaliste** : Implémenter une physique de boule précise incluant le mouvement linéaire, la vitesse angulaire (effet), la friction et la dynamique des collisions.
2.  **Visualisation 3D** : Créer un environnement de bowling immersif avec un éclairage, des matériaux et des contrôles de caméra appropriés.
3.  **Gestion des Utilisateurs** : Développer un système d'authentification sécurisé avec profils de joueurs et stockage persistant des données.
4.  **Système de Score** : Implémenter les règles officielles de score du bowling, y compris les strikes, spares et la logique complexe de la dixième frame.
5.  **Expérience Utilisateur** : Concevoir une interface graphique intuitive pour le contrôle du jeu et l'affichage des statistiques.
6.  **Intégration Audio** : Fournir un retour audio pour les événements du jeu afin d'améliorer l'immersion.

### Portée et Limitations

La portée du projet inclut :
*   Gameplay de bowling solo
*   Inscription et authentification des utilisateurs
*   Suivi des scores et classement
*   Physique réaliste de la boule avec contrôle de la puissance et de l'effet
*   Visualisation 3D de la piste et des quilles

Limitations actuelles :
*   Pas de support réseau multijoueur
*   Limité à 5 frames par partie (configurable)
*   Mots de passe stockés avec un chiffrement basique
*   Fonctionnalités graphiques avancées limitées (pas d'ombres dynamiques complexes)

---

## Méthodes et Matériels

### Technologies et Bibliothèques

Le projet MonBowling s'appuie sur plusieurs bibliothèques standards de l'industrie :

#### OGRE3D (Object-Oriented Graphics Rendering Engine)
*   **Usage** : Gestion du graphe de scène, rendu des entités, contrôle de la caméra, éclairage et système de matériaux.
*   **Composants Clés** : `SceneManager`, `Camera`, `SceneNode`, `Entity`, `Light`.

#### Bullet Physics
*   **Usage** : Dynamique des corps rigides, détection des collisions, simulation de la friction.
*   **Fonctionnalités Clés** : Formes de collision sphériques, corps rigides dynamiques, paramètres de friction (linéaire, roulement, pivotement).

#### MyGUI
*   **Usage** : Formulaires de connexion/inscription, menus de jeu, affichage du score, classements.
*   **Intégration** : Plateforme MyGUI OgrePlatform pour le rendu dans le contexte OGRE.

#### FMOD
*   **Usage** : Effets sonores pour le roulement de la boule, les collisions de quilles et les interactions UI.
*   **Fonctionnalités** : Audio spatial 3D, canaux sonores, contrôle du volume et du pitch.

### Architecture

#### Conception Orientée Objet
Le projet utilise des principes de programmation orientée objet :
*   **Patrons de Conception** :
    *   **Singleton** : Utilisé pour les gestionnaires (`PhysicsManager`, `GameManager`, `AudioManager`) afin d'assurer des instances uniques.
    *   **Fabrique (Factory)** : `ObjectFactory` pour la création des objets du jeu.
    *   **État (State)** : `GameStateMachine` pour gérer le flux du jeu.

#### Composants Principaux
*   `Application` : Contexte principal, initialisation et boucle de rendu.
*   `GameManager` : Coordinateur central de la logique du jeu.
*   `PhysicsManager` : Initialisation et mise à jour du monde physique.
*   `AudioManager` : Gestion des sons et positionnement audio 3D.
*   `CameraFollower` : Suivi dynamique de la caméra sur la boule.
*   `MyGUIManager` : Création de l'UI et gestion des événements.
*   `BowlingLogic` : Calcul des scores selon les règles officielles.

---

## Résultats

### Fonctionnalités Implémentées

#### 1. Système d'Authentification
*   Validation des entrées nom d'utilisateur/mot de passe.
*   Chiffrement des mots de passe avec OpenSSL.
*   Stockage persistant dans le fichier `players.dat`.
*   Profils joueurs avec historique des parties et calcul de la moyenne.

#### 2. Environnement 3D
*   Piste de bowling aux dimensions réalistes.
*   10 quilles en formation triangulaire standard.
*   Rendu 3D temps réel fluide (> 60 FPS).
*   Système de matériaux pour les différentes surfaces.

#### 3. Simulation Physique
*   **Mécanique de la Boule** : Masse et inertie réalistes, friction (linéaire/roulement).
*   **Système d'Effet (Spin)** : Rotation sur l'axe Y créant un mouvement latéral (Effet Magnus).
*   **Conditions d'Arrêt** : Détection de seuil de vitesse et limites de piste.

#### 4. Système de Score
*   Calcul frame par frame (Strikes, Spares, Open Frames).
*   Règles spéciales de la 10ème frame.
*   Affichage en temps réel des résultats.

#### 5. Gestion des États du Jeu
Machine à états robuste gérant : `MAIN_MENU`, `LOGIN`, `AIMING`, `ROLLING`, `SCORING`, `GAME_OVER`, etc. Transitions contrôlées et sûres.

#### 6. Système de Caméra
*   Caméra fixe pour la visée.
*   **Comportement Adaptatif du Suiveur** :
    *   **Anticipation** : Regarde devant la boule lors des lancers rapides.
    *   **Suivi (Tracking)** : Focus direct sur la boule à vitesse moyenne.
    *   **Ciblage (Targeting)** : Focus automatique sur les quilles (pinsLookAt) lorsque la boule s'arrête.
*   Mouvements fluides avec amortissement.

#### 7. Système Audio
*   Gestion des canaux sonores.
*   **Contrôle Dynamique du Pitch** : Ajuste la vitesse de lecture pour des effets de roulement réalistes.
*   Logique de collision intelligente (son déclenché au premier impact uniquement).

#### 8. Interface Utilisateur
*   Menus stylisés et intuitifs.
*   Affichage tête haute (HUD) pour le score et les frames.
*   Classement des meilleurs joueurs.

### Réalisations Techniques

1.  **Intégration Multi-Bibliothèques** : Coordination réussie entre OGRE3D, Bullet, MyGUI et FMOD.
2.  **Synchronisation Physique-Graphique** : Mise à jour transparente des transformées physiques vers le rendu graphique.
3.  **Gestion Avancée des Entrées** : Résolution des conflits d'intégration entre OgreBites et MyGUI (notamment le mappage manuel des touches spéciales comme Backspace via code ASCII).
4.  **Simulation Précise** : Trajectoires conformes à la physique et règles de score officielles.

---

## Discussion et Conclusion

### Analyse de l'Implémentation

#### Points Forts
*   **Architecture Modulaire** : La séparation claire des responsabilités facilite la maintenance.
*   **Physique Réaliste** : L'effet Magnus et la gestion fine des frictions créent un gameplay crédible.
*   **Score Précis** : La logique gère correctement toutes les subtilités du comptage des points au bowling.

#### Défis Rencontrés
*   **Alignement des Coordonnées** : Assurer la cohérence entre les systèmes de coordonnées d'OGRE et de Bullet.
*   **Mappage des Entrées** : L'intégration des systèmes d'entrée a nécessité un mappage manuel, MyGUI requérant des codes spécifiques pour certaines touches (ex: Backspace) non définis standardement dans OgreBites.
*   **Synchronisation des États** : La gestion des transitions (ex: ROLLING vers SCORING) a nécessité une synchronisation précise pour attendre l'arrêt complet de la boule et des quilles. Le positionnement de la logique de réinitialisation des quilles a été critique pour éviter des bugs de game flow.

### Limitations
*    **Fidélité Graphique** : L'éclairage et les matériaux restent basiques.
*   **Implémentation Audio** : Le système est fonctionnel avec contrôle de pitch, mais bénéficierait d'une plus grande variété d'échantillons sonores.
*   **Réseau** : Architecture conçue pour le jeu solo uniquement.

### Conclusion
Le projet MonBowling démontre avec succès l'intégration de technologies de jeu avancées pour créer une simulation 3D fonctionnelle et engageante. Les objectifs principaux de réalisme physique, de gestion utilisateur et de gameplay fluide ont été atteints. L'architecture modulaire et l'usage de patrons de conception solides fournissent une base excellente pour de futurs développements.

---

## Références

1. Documentation OGRE3D.
2. Manuel Utilisateur Bullet Physics.
3. Documentation MyGUI 3.4.
4. API FMOD Engine.
5. Règles de Score de l'United States Bowling Congress.

---

## Annexes

### Annexe A : Extraits de Code Clés

#### A.1 Initialisation de l'Application

```cpp
void Application::setup() {
    // Configuration de base
    OgreBites::ApplicationContext::setup();
    addInputListener(this);

    // Création du SceneManager
    Ogre::Root* root = getRoot();
    scene = root->createSceneManager();

    // Configuration du shader system
    Ogre::RTShader::ShaderGenerator* shadergen =
        Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    shadergen->addSceneManager(scene);

    // Création de la caméra
    cameraNode = scene->getRootSceneNode()->createChildSceneNode("MainCameraNode"); 
    camera = scene->createCamera("MainCamera");
    cameraNode->attachObject(camera);
    cameraNode->setPosition(Ogre::Vector3(0.0f, 2.0f, 12.5f));

    // Initialisation de l'AudioManager
    if (!AudioManager::getInstance()->initialize()) {
        OGRE_EXCEPT(Ogre::Exception::ERR_INTERNAL_ERROR, 
                    "Impossible d'initialiser AudioManager (FMOD)", 
                    "Application::setup");
    }

    // Configuration de la physique
    setupPhysics();

    // Création de la scène
    createScene();

    // Initialisation du gestionnaire de jeu
    GameManager::getInstance()->initialize(scene, camera, ball.get(), lane.get());
}
```

#### A.2 Mécanique de Lancer de Boule

```cpp
void BowlingBall::launch(const Ogre::Vector3& direction, float power, float spin) {
    if (ballBody) {
        Ogre::Vector3 normalizedDir = direction.normalisedCopy();
        
        // Application de la force linéaire (vitesse initiale)
        btVector3 velocity(normalizedDir.x * power,
                          normalizedDir.y * power, 
                          normalizedDir.z * power);
        ballBody->setLinearVelocity(velocity);
        
        // Application du spin (rotation sur Y pour effet hook/curve)
        btVector3 angularVelocity(
            0.0f,           // Pas de rotation sur X
            spin * 20.0f,   // Rotation principale sur Y
            0.0f            // Pas de rotation sur Z
        );
        
        ballBody->setAngularVelocity(angularVelocity);
        ballBody->activate(true);
        rolling = true;
    }
}
```

#### A.3 Implémentation de l'Effet (Effet Magnus)

```cpp
void BowlingBall::updateSpin(float deltaTime) {
    if (ballBody && rolling) {
        btVector3 currentVelocity = ballBody->getLinearVelocity();
        btVector3 currentAngular = ballBody->getAngularVelocity();
        
        float speed = currentVelocity.length();
        
        if (speed > 0.1f) {
            // Calculer la direction actuelle
            btVector3 direction = currentVelocity.normalized();
            
            // Force latérale basée sur le spin Y (effet Magnus simplifié)
            float spinEffect = currentAngular.y() * 0.3f;
            
            // Vecteur perpendiculaire à la direction (pour la force latérale)
            btVector3 rightVector(-direction.z(), 0, direction.x());
            
            // Appliquer une force latérale
            btVector3 sideForce = rightVector * spinEffect * speed * deltaTime;
            ballBody->applyCentralForce(sideForce);
            
            // Réduire progressivement le spin (friction)
            btVector3 dampedAngular = currentAngular * (1.0f - deltaTime * 0.005f);
            ballBody->setAngularVelocity(dampedAngular);
        }
    }
}
```

#### A.4 Calcul du Score de Bowling

```cpp
bool BowlingLogic::recordThrow(int pins) {
    if (gameFinished || pins < 0 || pins > 10) {
        return false;
    }
    
    rolls.push_back(pins);
    
    // Gestion de la dernière frame (10e frame)
    if (currentFrame == MAX_FRAMES - 1) {
        handleTenthFrame(pins);
    } else {
        // Frames normales (1-9)
        currentGame.throws[currentFrame].push_back(pins);
        
        if (pins == 10) { // Strike
            currentFrame++;
            currentThrow = 0;
        } else if (currentThrow == 0) {
            currentThrow = 1;
        } else {
            currentFrame++;
            currentThrow = 0;
        }
    }
    
    // Vérifier si le jeu est terminé
    if (currentFrame >= MAX_FRAMES) {
        calculateFinalScore();
        gameFinished = true;
    }
    
    return true;
}
```

#### A.5 Singleton Physics Manager

```cpp
class PhysicsManager {
private:
    static PhysicsManager* mInstance;
    std::unique_ptr<Ogre::Bullet::DynamicsWorld> mDynamicsWorld;
    Ogre::SceneManager* mSceneMgr;
    
    PhysicsManager() : mSceneMgr(nullptr) {}
    
public:
    static PhysicsManager* getInstance() {
        if (!mInstance) {
            mInstance = new PhysicsManager();
        }
        return mInstance;
    }
    
    void initialize(Ogre::SceneManager* sceneMgr) {
        mSceneMgr = sceneMgr;
        mDynamicsWorld = std::make_unique<Ogre::Bullet::DynamicsWorld>(
            sceneMgr, 
            Ogre::AxisAlignedBox(Ogre::Vector3(-100, -100, -100), 
                                 Ogre::Vector3(100, 100, 100)), 
            Ogre::Vector3(0, -9.81f, 0)
        );
    }
    
    void update(float deltaTime) {
        if (mDynamicsWorld) {
            mDynamicsWorld->stepSimulation(deltaTime);
        }
    }
};
```

### Annexe B : Fichiers de Configuration

#### B.1 Aperçu de CMakeLists.txt

Le projet utilise CMake pour la configuration de compilation multiplateforme. Aspects clés :

**Dépendances** :
- OGRE (avec composant Bites)
- Bullet Physics
- MyGUI (avec configuration manuelle si non trouvée)
- FMOD (avec détection d'architecture)
- SDL2 pour les entrées
- JsonCpp pour la sérialisation des données
- OpenSSL pour le chiffrement
- FreeType (dépendance MyGUI)

**Configuration de Compilation** :
- Standard C++14
- Fichiers sources collectés récursivement depuis le répertoire `src/`
- Répertoires d'inclusion pour toutes les dépendances
- Liaison des bibliothèques avec variantes optimisées/debug
- Configuration RPATH pour le chargement des bibliothèques à l'exécution
- Copie des fichiers de ressources (plugins.cfg, resources.cfg, MyGUI media)

**Extrait CMake Clé** :
```cmake
find_package(OGRE REQUIRED COMPONENTS Bites)
find_package(Bullet REQUIRED)
find_package(SDL2 REQUIRED)

include_directories(
    ${OGRE_INCLUDE_DIRS} 
    ${BULLET_INCLUDE_DIRS} 
    ${MYGUI_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/include
)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(BowlingGame ${SOURCES})

target_link_libraries(BowlingGame 
    ${OGRE_LIBRARIES} 
    ${BULLET_LIBRARIES} 
    ${MYGUI_LIBRARIES}
    ${FMOD_LIBRARY}
)
```

#### B.2 Configuration des Ressources

**resources.cfg** : Définit les emplacements des ressources pour OGRE
```
[General]
FileSystem=media/models
FileSystem=media/materials
FileSystem=media/textures
```

**plugins.cfg** : Spécifie les plugins OGRE à charger
```
PluginFolder=/usr/local/lib/OGRE
Plugin=RenderSystem_GL
Plugin=Plugin_ParticleFX
```

### Annexe C : Structure du Projet

```
MonBowling/
├── CMakeLists.txt              # Configuration de compilation
├── include/                    # Fichiers d'en-tête
│   ├── core/                   # Composants principaux du jeu
│   │   ├── Application.h
│   │   ├── GameManager.h
│   │   ├── GameState.h
│   │   ├── GameStateMachine.h
│   │   └── AimingSystem.h
│   ├── managers/               # Sous-systèmes gestionnaires
│   │   ├── AudioManager.h
│   │   ├── CameraController.h
│   │   ├── CameraFollower.h
│   │   ├── MyGUIManager.h
│   │   ├── PhysicsManager.h
│   │   ├── PlayerManager.h
│   │   └── ResourceManager.h
│   ├── objects/                # Objets du jeu
│   │   ├── BowlingBall.h
│   │   ├── BowlingLane.h
│   │   ├── BowlingObject.h
│   │   ├── BowlingPin.h
│   │   ├── ObjectFactory.h
│   │   └── Player.h
│   ├── states/                 # Gestion des états
│   │   └── ScoreManager.h
│   └── utils/                  # Classes utilitaires
│       ├── BowlingLogic.h
│       └── PinDetector.h
├── src/                        # Fichiers d'implémentation
│   ├── core/                   # (22 fichiers .cpp au total)
│   ├── managers/
│   ├── objects/
│   ├── states/
│   ├── utils/
│   └── main.cpp
├── media/                      # Actifs du jeu (Assets)
│   ├── models/                 # Maillages 3D (Meshes)
│   ├── materials/              # Définitions des matériaux
│   ├── textures/               # Images de texture
│   ├── sounds/                 # Fichiers audio
│   └── fonts/                  # Fichiers de police
├── external/                   # Bibliothèques tierces
│   └── mygui-master/
├── build/                      # Sortie de compilation
└── plugins.cfg, resources.cfg  # Configuration OGRE
```

### Annexe D : Instructions de Compilation et d'Exécution

#### Prérequis

**Logiciels Requis** :
- Compilateur C++ avec support C++14 (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.14 ou supérieur
- Git (pour cloner les dépendances)

**Bibliothèques Requises** :
- OGRE3D 14.x
- Bullet Physics 3.x
- MyGUI 3.4.x
- FMOD 2.x
- SDL2 2.x
- JsonCpp
- OpenSSL
- FreeType2

#### Installation (Ubuntu/Debian)

```bash
# Installer les dépendances système
sudo apt-get update
sudo apt-get install build-essential cmake git

# Installer OGRE3D
sudo apt-get install libogre-14-dev ogre-14-tools

# Installer Bullet Physics
sudo apt-get install libbullet-dev

# Installer les autres dépendances
sudo apt-get install libsdl2-dev libjsoncpp-dev libssl-dev libfreetype6-dev

# MyGUI et FMOD peuvent nécessiter une installation manuelle
# Suivez leur documentation respective
```

#### Compilation du Projet

```bash
# Cloner le dépôt (exemple)
cd /chemin/vers/MonBowling

# Créer le répertoire de build
mkdir build
cd build

# Configurer avec CMake
cmake ..

# Compiler
make -j$(nproc)

# L'exécutable sera créé sous : build/BowlingGame
```

#### Lancer le Jeu

```bash
# Depuis le répertoire build
./BowlingGame

# Ou depuis la racine du projet
cd /chemin/vers/MonBowling/build
./BowlingGame
```

#### Contrôles

**Menu Principal** :
- Cliquez sur "Login" pour accéder à un compte existant
- Cliquez sur "Register" pour créer un nouveau compte
- Cliquez sur "Quit" pour quitter

**En Jeu** :
- Mouvement de la souris : Viser avec la boule
- Clic souris : Définir la puissance et lancer
- Clavier : Contrôles supplémentaires (voir aide en jeu)

#### Dépannage

**Bibliothèques Manquantes** :
Si vous rencontrez des erreurs "library not found", assurez-vous que toutes les dépendances sont installées et que CMake peut les trouver. Vérifiez `CMakeCache.txt` pour les chemins des bibliothèques.

**Problèmes Graphiques** :
Assurez-vous que vos pilotes graphiques sont à jour et supportent OpenGL 3.3+.

**Erreurs FMOD** :
Vérifiez que les bibliothèques FMOD sont dans le bon chemin (`media/sounds/api/core/lib/`).

**MyGUI Non Trouvé** :
Le `CMakeLists.txt` inclut une configuration manuelle pour MyGUI. Assurez-vous que le chemin ligne 26 pointe vers votre installation MyGUI.

---

## Fin du Rapport

Ce rapport technique documente de manière exhaustive le projet MonBowling, couvrant tous les aspects, de l'architecture et de l'implémentation aux résultats et voies futures. Le projet démontre avec succès des techniques avancées de développement de jeux et sert de base solide pour de futures améliorations.
