#include "../../include/core/GameManager.h"
#include "../../include/managers/AudioManager.h" 
#include "../../include/states/ScoreManager.h" 
#include <OgreLogManager.h>
#include <OgreStringConverter.h>

// Constantes
const int MAX_FRAMES = 10;

// Initialisation du Singleton
GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance() {
    if (instance == nullptr) {
        instance = new GameManager();
    }
    return instance;
}

GameManager::GameManager()
    : currentFrame(0), currentRollInFrame(0),
     gameState(GameState::AIMING),
      sceneMgr(nullptr),
      camera(nullptr),
      ball(nullptr),
      lane(nullptr),
      shutdownRequested(false)
{
}

GameManager::~GameManager() {
    if (playerManager) {
        delete playerManager;
        playerManager = nullptr;
    }
}

void GameManager::initialize(Ogre::SceneManager* sceneMgr, Ogre::Camera* camera, BowlingBall* ball, BowlingLane* lane) {

    this->sceneMgr = sceneMgr; 
    this->camera = camera;    
    this->ball = ball;         
    this->lane = lane;         

    playerManager = new PlayerManager("saves/players.dat");

    // Initialisation des systèmes qui dépendent de ces pointeurs
    aimingSystem = std::make_unique<AimingSystem>(this->sceneMgr, this->camera);
    aimingSystem->initialize();

    pinDetector = std::make_unique<PinDetector>();
    if (this->lane) { 
        pinDetector->initialize(this->lane->getPins());
    } else {
         Ogre::LogManager::getSingleton().logError("ERREUR: BowlingLane non initialisé avant PinDetector");
    }

    cameraFollower = std::make_unique<CameraFollower>(this->camera, this->ball);
    cameraFollower->initialize();

    ScoreManager::getInstance()->initialize();  // Charger les sons
    AudioManager* audioMgr = AudioManager::getInstance();
    // Son de roulement : DÉSACTIVER la boucle car le fichier ne dure que 4 secondes
    // La répétition crée un effet de coupure désagréable
    if (!audioMgr->loadSound("bowling-roll/bowling_roll-nofadeout.ogg", "roll", false)) { // loop=false
        Ogre::LogManager::getSingleton().logWarning("Impossible de charger le son de roulement.");
    }
    if (!audioMgr->loadSound("bowling-strike/strike1.wav", "collision", false)) { // Pas en boucle
        Ogre::LogManager::getSingleton().logWarning("Impossible de charger le son de collision.");
    }

    resetGame();

    Ogre::LogManager::getSingleton().logMessage("GameManager initialisé pour un nouveau jeu.");
}

void GameManager::update(float deltaTime) {
    // Mise à jour des systèmes principaux
    if (ball) { 
        ball->update(deltaTime);
    }
    if (lane) { 
        lane->update(deltaTime);
    }
    if (aimingSystem) {
        aimingSystem->update(deltaTime);
    }
    if (pinDetector) {
        pinDetector->update(deltaTime);
    }
    if (cameraFollower) {
        cameraFollower->update(deltaTime);
    }

    // Logique des états de jeu
    switch (gameState) {
        case GameState::AIMING:
            handleAimingState(deltaTime);
            break;
        case GameState::POWER:
            handlePowerState(deltaTime);
            break;
        case GameState::ROLLING:
            handleRollingState(deltaTime);
            break;
        case GameState::SCORING:
            handleScoringState(deltaTime);
            break;
        case GameState::GAME_OVER:
            // Gérer l'état de fin de partie (affichage score final, option rejouer...)
            break;
    }

    // --- Détection de collision pour le son --- 
    // Idéalement, ceci serait géré par PhysicsManager ou PinDetector
    // qui appellerait directement AudioManager::getInstance()->playSound("collision");
    // En attendant, on peut le simuler ici si PinDetector expose une info
    if (gameState == GameState::ROLLING && pinDetector /*&& pinDetector->hasDetectedCollisionThisFrame()*/) { // Méthode hypothétique
         AudioManager::getInstance()->playSound("collision");
         //Ogre::LogManager::getSingleton().logMessage("GameManager: Son de collision déclenché (simulation).");
    }
}

// --- Gestion des entrées --- 

bool GameManager::handleMouseMove(const OgreBites::MouseMotionEvent& evt) {
    // La visée par souris n'est plus utilisée par défaut
    // if (gameState == GameState::AIMING && aimingSystem) {
    //     return aimingSystem->handleMouseMove(evt);
    // }
    return false;
}

bool GameManager::handleMousePress(const OgreBites::MouseButtonEvent& evt) {
    // Le clic souris n'est plus utilisé pour passer à POWER ou lancer
    // if (evt.button == OgreBites::BUTTON_LEFT) {
    //     if (gameState == GameState::AIMING && aimingSystem) {
    //         changeState(GameState::POWER);
    //         return true;
    //     } else if (gameState == GameState::POWER && aimingSystem) {
    //         // Le lancement se fait au relâchement de la touche UP maintenant
    //         // launchBall();
    //         return true;
    //     }
    // }
    return false;
}

bool GameManager::handleMouseRelease(const OgreBites::MouseButtonEvent& evt) {
    return false;
}

bool GameManager::handleKeyPress(const OgreBites::KeyboardEvent& evt) {
    // IMPORTANT : Ne pas traiter les touches de jeu si on est dans les menus
    // Vérifier l'état actuel de l'interface MyGUI
    GameState currentUIState = GameState::MAIN_MENU; // État par défaut
    
    // Si MyGUIManager existe, récupérer son état actuel
    // (vous devrez ajouter un getter dans MyGUIManager si ce n'est pas déjà fait)
    // Pour l'instant, on suppose qu'on est en jeu seulement si gameState != AIMING
    
    // Touche R pour réinitialiser le jeu complet - SEULEMENT EN JEU
    if (evt.keysym.sym == 'r' || evt.keysym.sym == 'R') {
        // Vérifier qu'on est bien en jeu (pas dans les menus)
        if (gameState == GameState::AIMING || gameState == GameState::POWER || 
            gameState == GameState::ROLLING || gameState == GameState::SCORING) {
            resetGame();
            return true;
        }
        return false; // Ignorer la touche R dans les menus
    }

    // Touche Espace pour passer de AIMING à POWER - SEULEMENT EN JEU
    if (gameState == GameState::AIMING && evt.keysym.sym == OgreBites::SDLK_SPACE) {
        changeState(GameState::POWER);
        return true;
    }

    // Transmettre les autres touches à AimingSystem si on est en état POWER
    if (gameState == GameState::POWER && aimingSystem) {
        aimingSystem->handleKeyPress(evt);
        // Note: handleKeyPress ne retourne pas de bool ici, on suppose qu'il gère l'événement
        return true; // Indique que l'événement a été potentiellement géré
    }

    return false;
}

// Nouvelle fonction pour gérer le relâchement de touche
bool GameManager::handleKeyRelease(const OgreBites::KeyboardEvent& evt) {
    // Si on est en état POWER et qu'on relâche HAUT (ou Z/W)
    if (gameState == GameState::POWER &&
        (evt.keysym.sym == OgreBites::SDLK_UP || evt.keysym.sym == 'z' || evt.keysym.sym == 'w'))
    {
        if (aimingSystem) {
            // Indiquer à AimingSystem de gérer le relâchement (il mettra mPowerInputActive à false)
            aimingSystem->handleKeyRelease(evt);
            // Lancer la boule
            launchBall();
            return true;
        }
    }
    return false;
}

// --- Logique des états --- 

void GameManager::changeState(GameState newState) {
    GameState oldState = gameState;
    if (oldState == newState) return;

    gameState = newState;
    Ogre::LogManager::getSingleton().logMessage("Changement d'état : " +
                                               gameStateToString(oldState) +
                                               " -> " +
                                               gameStateToString(newState));

    // Actions à l'entrée du nouvel état
    switch (newState) {
        case GameState::AIMING:
            // Arrêter le son de roulement s'il jouait encore
            AudioManager::getInstance()->stopSound("roll");
            if (aimingSystem) {
                aimingSystem->setAimingActive(true);
                aimingSystem->resetAiming(); // Réinitialise puissance/spin et cache overlays
            }
            
            if (cameraFollower) {
                if(!cameraFollower->isSequenceActive()) {
                   cameraFollower->resetToStartPosition();
                }
            }

            if (cameraFollower && !cameraFollower->isSequenceActive()) {
                ball->reset();
            }
            
            // CORRECTION: Réinitialiser les quilles seulement si on commence une nouvelle frame (pas entre 2 lancers)
            if (currentRollInFrame == 0 && lane) {
                 lane->resetPins();
            }
            if (pinDetector) {
                pinDetector->reset(); // Réinitialiser le détecteur pour la nouvelle visée
            }
            break;

        case GameState::POWER:
            if (aimingSystem) {
                aimingSystem->setAimingActive(false); // Désactiver la flèche de visée
                aimingSystem->startPowerPhase(); // Activer l'input puissance/spin et afficher overlays
            }
            break;

        case GameState::ROLLING:
            // Le son de roulement est joué dans launchBall()
            if (aimingSystem) {
                aimingSystem->resetAiming(); 
                aimingSystem->setAimingActive(false);
            }
            if (cameraFollower) {
                cameraFollower->startFollowing();
            }
            if (pinDetector) {
                pinDetector->startDetection(); // Commencer à détecter les quilles tombées
            }
            break;

        case GameState::SCORING:
            // Arrêter le son de roulement
            AudioManager::getInstance()->stopSound("roll");
            // La séquence caméra post-lancer est gérée dans CameraFollower::update
            // quand ball->isRolling() devient false.
            // On pourrait forcer l'arrêt du suivi ici si nécessaire :
            // if (cameraFollower) {
            //     cameraFollower->stopFollowing();
            // }
            break;

        case GameState::GAME_OVER:
             AudioManager::getInstance()->stopSound("roll"); // Sécurité
             Ogre::LogManager::getSingleton().logMessage("Partie terminée! Score final: " + Ogre::StringConverter::toString(ScoreManager::getInstance()->getCurrentScore()));
             // Afficher un message à l'utilisateur, proposer de rejouer (touche R?)
            break;
    }
}

void GameManager::handleAimingState(float deltaTime) {
    // La direction est gérée par la souris (si activé) ou fixe
    // Le passage à POWER se fait via la touche Espace (handleKeyPress)
}

void GameManager::handlePowerState(float deltaTime) {
    // La puissance/spin sont gérés par AimingSystem via handleKeyPress
    // Le lancement se fait via handleKeyRelease
}

void GameManager::handleRollingState(float deltaTime) {
    // Vérification si la boule a fini de rouler
    if (ball && !ball->isRolling()) {
        Ogre::LogManager::getSingleton().logMessage("Boule arrêtée. Passage à SCORING.");
        changeState(GameState::SCORING);
    }
    // Mettre à jour le son de roulement (volume basé sur vitesse?)
    // Pour l'instant, il joue en boucle jusqu'à SCORING ou AIMING.
}

void GameManager::handleScoringState(float deltaTime) {
    if (pinDetector && pinDetector->isDetectionComplete()) {
        int pinsThisRoll = pinDetector->getKnockedDownPinCount(); // Nombre de quilles tombées ce lancer
        ScoreManager::getInstance()->recordRoll(pinsThisRoll); // Enregistre le lancer via ScoreManager
        // La logique de progression de frame et de fin de partie est maintenant dans BowlingLogic
        // Vous devrez peut-être ajouter une méthode à ScoreManager ou BowlingLogic
        // pour vérifier si la partie est terminée ou si la frame est terminée.
        // Par exemple:
        // if (ScoreManager::getInstance()->isGameFinished()) {
        // changeState(GameState::GAME_OVER);
        // } else if (ScoreManager::getInstance()->isFrameFinished()) {
        // changeState(GameState::AIMING);
        // }
        // Pour l'instant, nous allons simplifier et passer à AIMING après chaque lancer pour la démo.
        changeState(GameState::AIMING); 
    } else {
        Ogre::LogManager::getSingleton().logWarning("Attente de PinDetector ou PinDetector non initialisé.");
    }
}

// --- Autres méthodes --- 
void GameManager::launchBall() {
    if (gameState != GameState::POWER || !aimingSystem || !ball) {
        Ogre::LogManager::getSingleton().logWarning("Tentative de lancement dans un état invalide ou systèmes non prêts.");
        return;
    }

    Ogre::Vector3 direction = aimingSystem->getAimingDirection().normalisedCopy(); // Normalisation
    float power = aimingSystem->getPower();
    float spin = aimingSystem->getSpinEffect();

    Ogre::LogManager::getSingleton().logMessage("Lancement: Dir=" + Ogre::StringConverter::toString(direction) +
                                               ", Power=" + Ogre::StringConverter::toString(power) +
                                               ", Spin=" + Ogre::StringConverter::toString(spin));

    ball->launch(direction, power, spin);

    // Jouer le son de roulement et le ralentir pour le rendre plus agréable
    AudioManager::getInstance()->playSound("roll");
    AudioManager::getInstance()->setPitch("roll", 0.7f); // Ralentir à 70% de la vitesse normale
    
    changeState(GameState::ROLLING);

    Ogre::LogManager::getSingleton().logMessage("Frame " + Ogre::StringConverter::toString(currentFrame) +
                                               ", Lancer " + Ogre::StringConverter::toString(currentRollInFrame) +
                                               ": Boule lancée.");
}

void GameManager::resetGame() {
    Ogre::LogManager::getSingleton().logMessage("Réinitialisation complète dujeu.");
    
    ScoreManager::getInstance()->resetScore(); // Réinitialise le score via ScoreManager
    // Arrêter les sons
    AudioManager::getInstance()->stopSound("roll");
    AudioManager::getInstance()->stopSound("collision");
    // Réinitialiser les systèmes (AimingSystem, CameraFollower, ball, lane)
    if (aimingSystem) {
        aimingSystem->resetAiming();
        aimingSystem->setAimingActive(true);
    }
    if (cameraFollower) {
        cameraFollower->resetToStartPosition();
    }
    if (ball) {
        ball->reset();
    }
    if (lane) {
        lane->resetPins();
    }
    changeState(GameState::AIMING); // Retourne à l'état de visée
}

GameState GameManager::getGameState() const {
    return gameState;
}

CameraFollower* GameManager::getCameraFollower() const {
    return cameraFollower.get();
}

PlayerManager* GameManager::getPlayerManager() const {
    return playerManager;
}

std::string GameManager::gameStateToString(GameState state) {
    switch (state) {
        case GameState::AIMING: return "AIMING";
        case GameState::POWER: return "POWER";
        case GameState::ROLLING: return "ROLLING";
        case GameState::SCORING: return "SCORING";
        case GameState::GAME_OVER: return "GAME_OVER";
        default: return "UNKNOWN";
    }
}

void GameManager::requestShutdown() {
    shutdownRequested = true;
}

bool GameManager::isShutdownRequested() const {
    return shutdownRequested;
}

