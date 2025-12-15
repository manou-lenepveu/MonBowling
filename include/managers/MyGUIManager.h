#ifndef MYGUIMANAGER_H
#define MYGUIMANAGER_H

#include <MyGUI.h>
#include <MyGUI_OgrePlatform.h>
#include <Ogre.h>
#include <OgreRenderWindow.h>
#include <OgreSceneManager.h>
#include "PlayerManager.h"
#include "../utils/BowlingLogic.h"
#include "../core/GameManager.h"
#include <Bites/OgreInput.h>
#include <Bites/OgreApplicationContext.h>

class MyGUIManager {
    private:
        MyGUI::Gui* mGUI;
        MyGUI::OgrePlatform* mPlatform;
        
        // Gestionnaires
        PlayerManager* mPlayerManager;
        BowlingLogic* mBowlingLogic;
        GameManager* gameManager;
        
        // État du jeu
        //GameState mCurrentState;
        GameState mCurrentState = GameState::MAIN_MENU;
        
        // Widgets principaux
        MyGUI::Widget* mMainPanel;
        
        // Widgets de connexion
        MyGUI::EditBox* mUsernameEdit;
        MyGUI::EditBox* mPasswordEdit;
        MyGUI::TextBox* mStatusText;
        
        // Widgets du jeu
        MyGUI::TextBox* mScoreDisplay;
        MyGUI::TextBox* mFrameDisplay;
        MyGUI::EditBox* mPinsInput;
        MyGUI::Button* mThrowButton;

        MyGUI::Widget* backgroundWidget;
        std::vector<MyGUI::Widget*> mLoadedLayoutWidgets;
        
    public:
        MyGUIManager();
        
        ~MyGUIManager();
        
        bool initialize(Ogre::RenderWindow* window, Ogre::SceneManager* sceneManager, PlayerManager* playerManager, GameManager* game);
        
        void shutdown() ;

        GameState getCurrentState();
        
        // Création des interfaces
        void createMainMenu() ;
        
        void createLoginInterface();

        void createRegisterInterface();
        
        void createGameMenu() ;
        
        void createGameInterface();
        
        // Gestionnaires d'événements
        void onLoginClick(MyGUI::Widget* sender) ;
        
        void onRegisterClick(MyGUI::Widget* sender);
        
        void onQuitClick(MyGUI::Widget* sender);
        
        void onDoLogin(MyGUI::Widget* sender) ;

        void onDoRegister(MyGUI::Widget* sender);

        void onBackToMainFromRegister(MyGUI::Widget* sender);
        
        void onBackToMain(MyGUI::Widget* sender) ;
        
        void onStartGame(MyGUI::Widget* sender) ;
        
        void onThrowBall(MyGUI::Widget* sender) ;
        
        void onBackToGameMenu(MyGUI::Widget* sender);
        
        void onLogout(MyGUI::Widget* sender) ;
        
        void onViewScores(MyGUI::Widget* sender) ;
        
        void onViewLeaderboard(MyGUI::Widget* sender);
        
        void onOkGameResultClicked(MyGUI::Widget* sender);

        // Gestionnaires des touches
        bool injectKeyPress(const OgreBites::KeyboardEvent& evt);
        bool injectKeyRelease(const OgreBites::KeyboardEvent& evt);
        bool injectMousePress(const OgreBites::MouseButtonEvent& evt);
        bool injectMouseRelease(const OgreBites::MouseButtonEvent& evt);
        bool injectMouseMove(const OgreBites::MouseMotionEvent& evt);

        

    private:
        void clearInterface();
        
        void updateGameDisplay();
        
        void showGameResult();
        // ...existing code...

        // Ajoute ces lignes :
        MyGUI::Button* createStyledButton(MyGUI::Widget* parent, const std::string& caption, const MyGUI::IntCoord& coord);
        void createFormField(MyGUI::Widget* parent, const std::string& label, int yPos, MyGUI::EditBox** editBox, bool isPassword = false);
        void createStatisticsPanel(MyGUI::Widget* parent);
        void createStatCard(MyGUI::Widget* parent, const std::string& title, const std::string& value, const MyGUI::IntCoord& coord, const MyGUI::Colour& color);
        void createActionButtonsPanel(MyGUI::Widget* parent);
        void createNavigationPanel(MyGUI::Widget* parent);
        void createGameHUD();
        void createGameControls(); // Si tu utilises cette méthode
        void createDecorationLines(MyGUI::Widget* parent); 
        void addBackgroundImage(const std::string& imagePath);

        // Fonctions de conversion pour les événements
        MyGUI::KeyCode convertOgreKeyToMyGUI(OgreBites::Keycode ogreKey);
        MyGUI::MouseButton convertOgreMouseButtonToMyGUI(unsigned char ogreButton);
};

#endif

