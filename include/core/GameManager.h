#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <Ogre.h>
#include <OgreInput.h>
#include <memory> 
#include <string> 

#include "AimingSystem.h"
#include "../states/ScoreManager.h"
#include "../utils/PinDetector.h"
#include "../managers/CameraFollower.h"
#include "../include/objects/BowlingBall.h"
#include "../include/objects/BowlingLane.h"
#include "../include/managers/PlayerManager.h"

// Forward declarations
namespace Ogre {
    class SceneManager;
    class Camera;
    class Quaternion;
}
namespace OgreBites {
    class MouseMotionEvent;
    class MouseButtonEvent;
    class KeyboardEvent;
}

enum class GameState {
    // États de jeu principaux
    MAIN_MENU,
    LOGIN,
    REGISTER,
    GAME_MENU,
    AIMING,
    POWER,
    ROLLING,
    SCORING,
    GAME_OVER,
    PLAYING,
    
    // États UI supplémentaires
    VIEW_SCORES,
    LEADERBOARD,
    PAUSE_MENU
};


class GameManager {
    private:
        GameManager();
        ~GameManager();

        // Empêcher la copie (Singleton)
        GameManager(const GameManager&) = delete;
        GameManager& operator=(const GameManager&) = delete;

        // Instance unique
        static GameManager* instance;

        // --- Membres --- 
        GameState gameState;
        Ogre::SceneManager* sceneMgr;
        Ogre::Camera* camera;
        BowlingBall* ball; 
        BowlingLane* lane; 
        PlayerManager* playerManager;

        int currentFrame = 0;
        int currentRollInFrame = 0;

        // Systèmes gérés par GameManager
        std::unique_ptr<AimingSystem> aimingSystem;
        std::unique_ptr<PinDetector> pinDetector;
        std::unique_ptr<CameraFollower> cameraFollower;

        bool shutdownRequested;

        // --- Méthodes privées pour la logique des états --- 
        void handleAimingState(float deltaTime);
        void handlePowerState(float deltaTime);
        void handleRollingState(float deltaTime);
        void handleScoringState(float deltaTime);

        // Utilitaire pour convertir l'état en chaîne (pour les logs)
        std::string gameStateToString(GameState state);

    public:
        // Méthode statique pour obtenir l'instance (Singleton)
        static GameManager* getInstance();

        // Initialisation
        void initialize(Ogre::SceneManager* sceneMgr, Ogre::Camera* camera, BowlingBall* ball, BowlingLane* lane);

        // Mise à jour principale
        void update(float deltaTime);

        // Réinitialisation complète du jeu
        void resetGame();

        // Lancement de la boule (appelé depuis handleKeyRelease)
        void launchBall();

        // Obtient l'état actuel du jeu
        GameState getGameState() const;
        CameraFollower* getCameraFollower() const;
        PlayerManager* getPlayerManager() const;

        // Change l'état du jeu
        void changeState(GameState newState);

        // --- Gestionnaires d'événements d'entrée --- 
        bool handleMouseMove(const OgreBites::MouseMotionEvent& evt);
        bool handleMousePress(const OgreBites::MouseButtonEvent& evt);
        bool handleMouseRelease(const OgreBites::MouseButtonEvent& evt);
        bool handleKeyPress(const OgreBites::KeyboardEvent& evt);
        bool handleKeyRelease(const OgreBites::KeyboardEvent& evt);

        void requestShutdown();
        bool isShutdownRequested() const;

};

#endif 

