#include "../../include/managers/MyGUIManager.h"
#include <iostream>

MyGUIManager::MyGUIManager() : mGUI(nullptr), mPlatform(nullptr), 
                mPlayerManager(nullptr), mBowlingLogic(nullptr),
                mCurrentState(GameState::MAIN_MENU),
                mMainPanel(nullptr),           
                mUsernameEdit(nullptr),        
                mPasswordEdit(nullptr),        
                mStatusText(nullptr),          
                mScoreDisplay(nullptr),        
                mFrameDisplay(nullptr),        
                mPinsInput(nullptr),           
                mThrowButton(nullptr),
                backgroundWidget(nullptr) {} 


                MyGUIManager::~MyGUIManager() {
    shutdown();
}

bool MyGUIManager::initialize(Ogre::RenderWindow* window, Ogre::SceneManager* sceneManager, PlayerManager* playerManager, GameManager* game) {
    mPlatform = new MyGUI::OgrePlatform();
    mPlatform->initialise(window, sceneManager);
    
    mGUI = new MyGUI::Gui();
    mGUI->initialise();
    
    mPlayerManager = playerManager;
    mBowlingLogic = new BowlingLogic();
    gameManager = game;
    
    createMainMenu();
    return true;
}

void MyGUIManager::shutdown() {
    clearInterface();
    
    if (mBowlingLogic) {
        delete mBowlingLogic;
        mBowlingLogic = nullptr;
    }
    
    if (mPlayerManager) {
        mPlayerManager = nullptr;
    }
    
    if (mGUI) {
        try {
            mGUI->shutdown();
            delete mGUI;
        } catch (const std::exception& e) {
            std::cerr << "Error shutting down GUI: " << e.what() << std::endl;
        }
        mGUI = nullptr;
    }
    
    if (mPlatform) {
        try {
            mPlatform->shutdown();
            delete mPlatform;
        } catch (const std::exception& e) {
            std::cerr << "Error shutting down platform: " << e.what() << std::endl;
        }
        mPlatform = nullptr;
    }
}

//getter current state
GameState MyGUIManager::getCurrentState() {
    return mCurrentState;
}

// Création des interfaces
void MyGUIManager::createMainMenu() {
    clearInterface();
    //MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    mLoadedLayoutWidgets = MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");

    mCurrentState = GameState::MAIN_MENU;
    
    // Arrière-plan plein écran TRÈS SOMBRE pour contraste maximal
    mMainPanel = mGUI->createWidget<MyGUI::Widget>("PanelEmpty", 
        MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default, "Main");
    
    // Fond NOIR pour contraste maximal avec textes rouges
    mMainPanel->setColour(MyGUI::Colour(0.0, 0.0, 0.0, 0.95)); // Noir presque opaque
    
    // Panneau de contenu principal CENTRÉ (1920-700)/2 = 610px
    auto contentPanel = mMainPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(610, 200, 700, 680), MyGUI::Align::Default); // Centré à l'écran
    contentPanel->setColour(MyGUI::Colour(0.05, 0.05, 0.08, 1.0)); // Gris très foncé
    contentPanel->setAlpha(1.0);
    
    // Panneau semi-transparent derrière le titre pour meilleure lisibilité
    auto titleBackground = contentPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(50, 30, 700, 120), MyGUI::Align::Default);
    titleBackground->setColour(MyGUI::Colour(0.0, 0.0, 0.0, 0.7)); // Fond noir semi-transparent
    
    // Titre principal en ROUGE VIF - taille réduite
    auto title = contentPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 40, 700, 80), MyGUI::Align::HStretch);
    title->setCaption("BOWLING CHAMPIONSHIP");
    title->setTextAlign(MyGUI::Align::Center);
    title->setTextColour(MyGUI::Colour(1.0, 0.1, 0.1, 1.0)); // ROUGE VIF
    title->setFontName("DejaVuSans-32"); // Taille réduite à 32
    
    // Sous-titre en ROUGE plus clair - taille réduite
    auto subtitle = contentPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 130, 700, 40), MyGUI::Align::HStretch);
    subtitle->setCaption("Vivez l'expérience ultime du bowling");
    subtitle->setTextAlign(MyGUI::Align::Center);
    subtitle->setTextColour(MyGUI::Colour(1.0, 0.3, 0.3, 1.0)); // Rouge plus clair
    subtitle->setFontName("DejaVuSans-20"); // Taille réduite à 20

    
    // Zone des boutons CENTRÉS - taille réduite
    int buttonY = 200;
    int buttonSpacing = 75;
    int buttonWidth = 400;
    int buttonHeight = 60;
    int buttonX = (700 - buttonWidth) / 2; // Centrer horizontalement (150px)
    
    // Bouton Se connecter - AGRANDI
    auto loginBtn = createStyledButton(contentPanel, "SE CONNECTER", 
        MyGUI::IntCoord(buttonX, buttonY, buttonWidth, buttonHeight));
    loginBtn->setColour(MyGUI::Colour(0.2, 0.6, 0.9, 1.0)); // Bleu vif
    loginBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onLoginClick);
    
    buttonY += buttonSpacing;
    
    // Bouton S'inscrire - AGRANDI
    auto registerBtn = createStyledButton(contentPanel, "S'INSCRIRE", 
        MyGUI::IntCoord(buttonX, buttonY, buttonWidth, buttonHeight));
    registerBtn->setColour(MyGUI::Colour(0.3, 0.8, 0.3, 1.0)); // Vert vif
    registerBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onRegisterClick);
    
    buttonY += buttonSpacing;
    
    // Bouton Jouer - AGRANDI
    auto playBtn = createStyledButton(contentPanel, "JOUER", 
        MyGUI::IntCoord(buttonX, buttonY, buttonWidth, buttonHeight));
    playBtn->setColour(MyGUI::Colour(0.9, 0.5, 0.1, 1.0)); // Orange vif
    playBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onStartGame);
    
    buttonY += buttonSpacing;
    
    // Bouton Quitter - AGRANDI
    auto quitBtn = createStyledButton(contentPanel, "QUITTER", 
        MyGUI::IntCoord(buttonX, buttonY, buttonWidth, buttonHeight));
    quitBtn->setColour(MyGUI::Colour(0.8, 0.2, 0.2, 1.0)); // Rouge vif
    quitBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onQuitClick);
    
    // Décoration - lignes de style
    createDecorationLines(contentPanel);
}

void MyGUIManager::createLoginInterface() {
    clearInterface();
    //MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    mLoadedLayoutWidgets = MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    mCurrentState = GameState::LOGIN;
    
    // Arrière-plan plein écran
    mMainPanel = mGUI->createWidget<MyGUI::Widget>("PanelEmpty", 
        MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default, "Main");
    
    // SOLUTION : Utiliser une couleur sombre au lieu de l'image lumineuse  
    mMainPanel->setColour(MyGUI::Colour(0.01, 0.02, 0.04, 1.0)); // Bleu très foncé
    
    // Plus besoin d'image ni d'overlay
    addBackgroundImage("bendigo.jpg");  // COMMENTÉ
    // auto overlay = ...  // COMMENTÉ
    
    // Panneau de connexion moderne
    auto loginPanel = mMainPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(560, 290, 800, 500), MyGUI::Align::Default);
    loginPanel->setColour(MyGUI::Colour(0.08, 0.12, 0.2, 1.0)); // Complètement opaque
    loginPanel->setAlpha(1.0); // Opacité maximale
    
    // Titre avec effet
    auto title = loginPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 30, 800, 70), MyGUI::Align::HStretch);
    title->setCaption("CONNEXION");
    title->setTextAlign(MyGUI::Align::Center);
    title->setTextColour(MyGUI::Colour(1.0, 1.0, 1.0, 1.0)); // Blanc pur
    title->setFontName("DejaVuSans-42");
    
    // Zone de formulaire stylée
    auto formPanel = loginPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(100, 120, 600, 280), MyGUI::Align::Default);
    formPanel->setColour(MyGUI::Colour(0.12, 0.16, 0.24, 0.8));
    
    // Champ nom d'utilisateur avec style moderne
    auto userLabel = formPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(50, 40, 200, 35), MyGUI::Align::Default);
    userLabel->setCaption("UTILISATEUR");
    userLabel->setTextColour(MyGUI::Colour(1.0, 1.0, 1.0, 1.0)); // Blanc pur
    userLabel->setFontName("DejaVuSans-18");
    
    mUsernameEdit = formPanel->createWidget<MyGUI::EditBox>("EditBox",
        MyGUI::IntCoord(50, 75, 500, 45), MyGUI::Align::Default);
    mUsernameEdit->setTextColour(MyGUI::Colour::White);
    mUsernameEdit->setColour(MyGUI::Colour(0.15, 0.2, 0.3, 1.0));
    mUsernameEdit->setFontName("DejaVuSans-16");
    
    // Champ mot de passe
    auto passLabel = formPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(50, 140, 200, 35), MyGUI::Align::Default);
    passLabel->setCaption("MOT DE PASSE");
    passLabel->setTextColour(MyGUI::Colour(1.0, 1.0, 1.0, 1.0)); // Blanc pur
    passLabel->setFontName("DejaVuSans-18");
    
    mPasswordEdit = formPanel->createWidget<MyGUI::EditBox>("EditBox",
        MyGUI::IntCoord(50, 175, 500, 45), MyGUI::Align::Default);
    mPasswordEdit->setEditPassword(true);
    mPasswordEdit->setTextColour(MyGUI::Colour::White);
    mPasswordEdit->setColour(MyGUI::Colour(0.15, 0.2, 0.3, 1.0));
    mPasswordEdit->setFontName("DejaVuSans-16");
    
    // Boutons d'action stylés
    auto loginBtn = createStyledButton(loginPanel, "SE CONNECTER", 
        MyGUI::IntCoord(200, 420, 180, 50));
    loginBtn->setColour(MyGUI::Colour(0.2, 0.7, 0.4, 1.0));
    loginBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onDoLogin);
    
    auto backBtn = createStyledButton(loginPanel, "RETOUR", 
        MyGUI::IntCoord(420, 420, 180, 50));
    backBtn->setColour(MyGUI::Colour(0.5, 0.5, 0.6, 1.0));
    backBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onBackToMain);
    
    // Message de statut
    mStatusText = loginPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(100, 350, 600, 40), MyGUI::Align::Default);
    mStatusText->setTextColour(MyGUI::Colour(1.0, 0.3, 0.3, 1.0));
    mStatusText->setTextAlign(MyGUI::Align::Center);
    mStatusText->setFontName("DejaVuSans-16");
}

void MyGUIManager::createGameMenu() {
    clearInterface();
    //MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    // mLoadedLayoutWidgets = MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    mCurrentState = GameState::GAME_MENU;
    
    // Arrière-plan avec dégradé
    mMainPanel = mGUI->createWidget<MyGUI::Widget>("PanelEmpty", 
        MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default, "Main");
    mMainPanel->setColour(MyGUI::Colour(0.03, 0.08, 0.15, 1.0));
    
    // Panneau principal du dashboard
    auto dashboardPanel = mMainPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(160, 80, 1600, 920), MyGUI::Align::Default);
    dashboardPanel->setColour(MyGUI::Colour(0.08, 0.12, 0.18, 0.95));
    
    // Header avec nom du joueur
    std::string welcome = "Bienvenue, " + mPlayerManager->getCurrentPlayer()->getUsername();
    auto welcomeText = dashboardPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 30, 1600, 70), MyGUI::Align::HStretch);
    welcomeText->setCaption(welcome);
    welcomeText->setTextAlign(MyGUI::Align::Center);
    welcomeText->setTextColour(MyGUI::Colour(0.9, 0.7, 0.2, 1.0));
    welcomeText->setFontName("DejaVuSans-48");
    
    // Panneau des statistiques avec design moderne
    createStatisticsPanel(dashboardPanel);
    
    // Zone des actions principales
    createActionButtonsPanel(dashboardPanel);
    
    // Panneau de navigation
    createNavigationPanel(dashboardPanel);
}

void MyGUIManager::createGameInterface() {
    clearInterface();
    mCurrentState = GameState::PLAYING;
    mBowlingLogic->startNewGame();
    
    // Interface de jeu plein écran minimaliste
    mMainPanel = mGUI->createWidget<MyGUI::Widget>("PanelEmpty", 
        MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default, "Main");
    mMainPanel->setColour(MyGUI::Colour(0.0, 0.0, 0.0, 0.3)); // Overlay subtil
    
    // HUD supérieur
    createGameHUD();
    
    // Panneau de contrôle en bas
    createGameControls();
}

void MyGUIManager::createRegisterInterface() {
    clearInterface();
    //MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");
    mLoadedLayoutWidgets = MyGUI::LayoutManager::getInstance().loadLayout("test.layout", "Main");

    mCurrentState = GameState::REGISTER; 

    mMainPanel = mGUI->createWidget<MyGUI::Widget>("PanelEmpty", 
        MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default, "Main");

    // SOLUTION : Utiliser une couleur sombre au lieu de l'image lumineuse
    mMainPanel->setColour(MyGUI::Colour(0.01, 0.02, 0.04, 1.0)); // Bleu très foncé
    
    // Plus besoin d'image ni d'overlay
    // addBackgroundImage("bendigo.jpg");  // COMMENTÉ
    // auto overlay = ...  // COMMENTÉ

    auto registerPanel = mMainPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(560, 250, 800, 580), MyGUI::Align::Default);
    registerPanel->setColour(MyGUI::Colour(0.08, 0.12, 0.2, 1.0)); // Complètement opaque
    
    // Titre d'inscription
    auto title = registerPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 30, 800, 70), MyGUI::Align::HStretch);
    title->setCaption("CRÉER UN COMPTE");
    title->setTextAlign(MyGUI::Align::Center);
    title->setTextColour(MyGUI::Colour(1.0, 1.0, 1.0, 1.0)); // Blanc pur
    title->setFontName("DejaVuSans-42");

    // Formulaire d'inscription stylé
    auto formPanel = registerPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(100, 120, 600, 350), MyGUI::Align::Default);
    formPanel->setColour(MyGUI::Colour(0.12, 0.16, 0.24, 0.8));

    // Champs de saisie avec design moderne
    createFormField(formPanel, "NOUVEL UTILISATEUR", 40, &mUsernameEdit);
    createFormField(formPanel, "NOUVEAU MOT DE PASSE", 140, &mPasswordEdit, true);

    // Message d'information
    auto infoText = formPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(50, 240, 500, 60), MyGUI::Align::Default);
    infoText->setCaption("Créez votre compte pour sauvegarder\nvos scores et suivre vos progrès");
    infoText->setTextColour(MyGUI::Colour(0.6, 0.7, 0.8, 1.0));
    infoText->setTextAlign(MyGUI::Align::Center);
    infoText->setFontName("DejaVuSans-14");

    // Boutons d'action
    auto registerBtn = createStyledButton(registerPanel, "CRÉER LE COMPTE", 
        MyGUI::IntCoord(200, 500, 180, 50));
    registerBtn->setColour(MyGUI::Colour(0.3, 0.7, 0.3, 1.0));
    registerBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onDoRegister);
    
    auto backBtn = createStyledButton(registerPanel, "RETOUR", 
        MyGUI::IntCoord(420, 500, 180, 50));
    backBtn->setColour(MyGUI::Colour(0.5, 0.5, 0.6, 1.0));
    backBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onBackToMainFromRegister);

    // Message de statut
    mStatusText = registerPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(100, 430, 600, 40), MyGUI::Align::Default);
    mStatusText->setTextColour(MyGUI::Colour(1.0, 0.3, 0.3, 1.0));
    mStatusText->setTextAlign(MyGUI::Align::Center);
    mStatusText->setFontName("DejaVuSans-16");
}

void MyGUIManager::addBackgroundImage(const std::string& imageName) {
    if (!mMainPanel) {
        std::cerr << "Error: mMainPanel is null" << std::endl;
        return;
    }
    
    if (backgroundWidget) {
        MyGUI::Gui::getInstance().destroyWidget(backgroundWidget);
        backgroundWidget = nullptr;
    }
    
    try {
        // Créer l'image de fond
        backgroundWidget = mMainPanel->createWidget<MyGUI::ImageBox>(
            "ImageBox", MyGUI::IntCoord(0, 0, 1920, 1080), MyGUI::Align::Default
        );
        static_cast<MyGUI::ImageBox*>(backgroundWidget)->setImageTexture(imageName);
        backgroundWidget->setAlpha(1.0);
        
        std::cerr << "Background image '" << imageName << "' loaded successfully" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading background image '" << imageName << "': " << e.what() << std::endl;
        if (backgroundWidget) {
            MyGUI::Gui::getInstance().destroyWidget(backgroundWidget);
            backgroundWidget = nullptr;
        }
    }
}

// ===== MÉTHODES UTILITAIRES POUR LE DESIGN =====

MyGUI::Button* MyGUIManager::createStyledButton(MyGUI::Widget* parent, const std::string& caption, 
                                               const MyGUI::IntCoord& coord) {
    auto button = parent->createWidget<MyGUI::Button>("Button", coord, MyGUI::Align::Default);
    button->setCaption(caption);
    button->setTextColour(MyGUI::Colour(0.0, 0.0, 0.0, 1.0)); // TEXTE NOIR pour contraste sur boutons colorés
    button->setFontName("DejaVuSans-20"); // Taille 20
    return button;
}

void MyGUIManager::createFormField(MyGUI::Widget* parent, const std::string& label, 
                                  int yPos, MyGUI::EditBox** editBox, bool isPassword) {
    auto fieldLabel = parent->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(50, yPos, 200, 35), MyGUI::Align::Default);
    fieldLabel->setCaption(label);
    fieldLabel->setTextColour(MyGUI::Colour(0.7, 0.8, 0.9, 1.0));
    fieldLabel->setFontName("DejaVuSans-16");
    
    *editBox = parent->createWidget<MyGUI::EditBox>("EditBox",
        MyGUI::IntCoord(50, yPos + 35, 500, 45), MyGUI::Align::Default);
    (*editBox)->setTextColour(MyGUI::Colour::White);
    (*editBox)->setColour(MyGUI::Colour(0.15, 0.2, 0.3, 1.0));
    (*editBox)->setFontName("DejaVuSans-16");
    
    if (isPassword) {
        (*editBox)->setEditPassword(true);
    }
}

void MyGUIManager::createStatisticsPanel(MyGUI::Widget* parent) {
    auto statsPanel = parent->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(100, 120, 1400, 200), MyGUI::Align::Default);
    statsPanel->setColour(MyGUI::Colour(0.12, 0.16, 0.24, 0.9));
    
    Player* player = mPlayerManager->getCurrentPlayer();
    
    // Titre de la section statistiques
    auto statsTitle = statsPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 20, 1400, 40), MyGUI::Align::HStretch);
    statsTitle->setCaption("VOS STATISTIQUES");
    statsTitle->setTextAlign(MyGUI::Align::Center);
    statsTitle->setTextColour(MyGUI::Colour(0.8, 0.9, 1.0, 1.0));
    statsTitle->setFontName("DejaVuSans-24");
    
    // Cartes de statistiques
    createStatCard(statsPanel, "PARTIES JOUÉES", std::to_string(player->getGamesPlayed()), 
                   MyGUI::IntCoord(100, 80, 300, 100), MyGUI::Colour(0.2, 0.6, 0.8, 1.0));
    
    createStatCard(statsPanel, "MEILLEUR SCORE", std::to_string(player->getBestScore()), 
                   MyGUI::IntCoord(450, 80, 300, 100), MyGUI::Colour(0.8, 0.4, 0.2, 1.0));
    
    createStatCard(statsPanel, "MOYENNE", std::to_string((int)player->getAverageScore()), 
                   MyGUI::IntCoord(800, 80, 300, 100), MyGUI::Colour(0.3, 0.7, 0.3, 1.0));
    
    createStatCard(statsPanel, "RANG", "Champion", 
                   MyGUI::IntCoord(1000, 80, 300, 100), MyGUI::Colour(0.9, 0.7, 0.2, 1.0));
}

void MyGUIManager::createStatCard(MyGUI::Widget* parent, const std::string& title, 
                                 const std::string& value, const MyGUI::IntCoord& coord, 
                                 const MyGUI::Colour& color) {
    auto card = parent->createWidget<MyGUI::Widget>("PanelEmpty", coord, MyGUI::Align::Default);
    card->setColour(color);
    card->setAlpha(0.8);
    
    auto cardTitle = card->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 15, coord.width, 25), MyGUI::Align::HStretch);
    cardTitle->setCaption(title);
    cardTitle->setTextAlign(MyGUI::Align::Center);
    cardTitle->setTextColour(MyGUI::Colour::White);
    cardTitle->setFontName("DejaVuSans-14");
    
    auto cardValue = card->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 45, coord.width, 40), MyGUI::Align::HStretch);
    cardValue->setCaption(value);
    cardValue->setTextAlign(MyGUI::Align::Center);
    cardValue->setTextColour(MyGUI::Colour::White);
    cardValue->setFontName("DejaVuSans-28");
}

void MyGUIManager::createActionButtonsPanel(MyGUI::Widget* parent) {
    auto actionsPanel = parent->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(100, 350, 1400, 300), MyGUI::Align::Default);
    
    // Titre de la section
    auto actionsTitle = actionsPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(0, 20, 1400, 40), MyGUI::Align::HStretch);
    actionsTitle->setCaption("ACTIONS RAPIDES");
    actionsTitle->setTextAlign(MyGUI::Align::Center);
    actionsTitle->setTextColour(MyGUI::Colour(0.8, 0.9, 1.0, 1.0));
    actionsTitle->setFontName("DejaVuSans-24");
    
    // Boutons d'action avec icônes conceptuelles
    auto playBtn = createStyledButton(actionsPanel, "🎳 NOUVELLE PARTIE", 
        MyGUI::IntCoord(200, 100, 300, 80));
    playBtn->setColour(MyGUI::Colour(0.2, 0.7, 0.4, 1.0));
    playBtn->setFontName("DejaVuSans-20");
    playBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onStartGame);
    
    auto scoresBtn = createStyledButton(actionsPanel, "📊 MES SCORES", 
        MyGUI::IntCoord(550, 100, 300, 80));
    scoresBtn->setColour(MyGUI::Colour(0.2, 0.6, 0.8, 1.0));
    scoresBtn->setFontName("DejaVuSans-20");
    scoresBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onViewScores);
    
    auto leaderBtn = createStyledButton(actionsPanel, "🏆 CLASSEMENT", 
        MyGUI::IntCoord(900, 100, 300, 80));
    leaderBtn->setColour(MyGUI::Colour(0.8, 0.4, 0.2, 1.0));
    leaderBtn->setFontName("DejaVuSans-20");
    leaderBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onViewLeaderboard);
}

void MyGUIManager::createNavigationPanel(MyGUI::Widget* parent) {
    auto navPanel = parent->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(100, 700, 1400, 150), MyGUI::Align::Default);
    navPanel->setColour(MyGUI::Colour(0.12, 0.16, 0.24, 0.9));
    
    // Bouton de déconnexion stylé
    auto logoutBtn = createStyledButton(navPanel, "DÉCONNEXION", 
        MyGUI::IntCoord(600, 50, 200, 50));
    logoutBtn->setColour(MyGUI::Colour(0.6, 0.2, 0.2, 1.0));
    logoutBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onLogout);
}

void MyGUIManager::createGameHUD() {
    // HUD moderne pour le jeu
    auto hudPanel = mMainPanel->createWidget<MyGUI::Widget>("PanelEmpty",
        MyGUI::IntCoord(0, 0, 1920, 150), MyGUI::Align::Default);
    hudPanel->setColour(MyGUI::Colour(0.0, 0.0, 0.0, 0.6));
    
    mScoreDisplay = hudPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(100, 30, 400, 50), MyGUI::Align::Default);
    mScoreDisplay->setTextColour(MyGUI::Colour(0.9, 0.9, 0.9, 1.0));
    mScoreDisplay->setFontName("DejaVuSans-32");
    
    mFrameDisplay = hudPanel->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(100, 85, 400, 40), MyGUI::Align::Default);
    mFrameDisplay->setTextColour(MyGUI::Colour(0.7, 0.8, 0.9, 1.0));
    mFrameDisplay->setFontName("DejaVuSans-20");
}

void MyGUIManager::createDecorationLines(MyGUI::Widget* parent) {
    // TODO: Ajoute ici le code pour dessiner les lignes décoratives si besoin
}

void MyGUIManager::createGameControls() {
    // TODO: Ajoute ici le code pour créer les contrôles du jeu si besoin
}

// Gestionnaires d'événements
void MyGUIManager::onLoginClick(MyGUI::Widget* sender) {
    createLoginInterface();
}

void MyGUIManager::onRegisterClick(MyGUI::Widget* sender) {
    // Similaire à createLoginInterface mais pour l'inscription
    createRegisterInterface();
}

void MyGUIManager::onQuitClick(MyGUI::Widget* sender) {
    if (gameManager) {
        gameManager->requestShutdown(); 
    }
}


void MyGUIManager::onDoLogin(MyGUI::Widget* sender) {
    std::string username = mUsernameEdit->getCaption();
    std::string password = mPasswordEdit->getCaption();
    
    if (mPlayerManager->login(username, password)) {
        createGameMenu();
    } else {
        mStatusText->setCaption("Nom d'utilisateur ou mot de passe incorrect");
    }
}

void MyGUIManager::onBackToMain(MyGUI::Widget* sender) {
    createMainMenu();
}

void MyGUIManager::onStartGame(MyGUI::Widget* sender) {
    createGameInterface();
}

void MyGUIManager::onThrowBall(MyGUI::Widget* sender) {
    try {
        int pins = std::stoi(mPinsInput->getCaption().asUTF8());
        if (mBowlingLogic->recordThrow(pins)) {
            mPinsInput->setCaption("");
            updateGameDisplay();
            
            if (mBowlingLogic->isGameFinished()) {
                // Sauvegarder le score
                mPlayerManager->saveGame(mBowlingLogic->getCurrentGame());
                
                // Afficher le résultat final
                showGameResult();
            }
        }
    } catch (const std::exception&) {
        // Entrée invalide
    }
}

void MyGUIManager::onBackToGameMenu(MyGUI::Widget* sender) {
    createGameMenu();
}

void MyGUIManager::onLogout(MyGUI::Widget* sender) {
    mPlayerManager->logout();
    createMainMenu();
}

void MyGUIManager::onDoRegister(MyGUI::Widget* sender) {
    std::string username = mUsernameEdit->getCaption(); 
    std::string password = mPasswordEdit->getCaption(); 

    if (mPlayerManager->registerUser(username, password)) { 
        mStatusText->setCaption("Inscription réussie ! Connectez-vous.");
        createLoginInterface(); 
    } else {
        mStatusText->setCaption("Erreur d'inscription. Nom d'utilisateur déjà pris ou invalide.");
    }
}

void MyGUIManager::onBackToMainFromRegister(MyGUI::Widget* sender) {
    createMainMenu();
}

/// Gestionnaires des touches
// Conversion des codes de touches OgreBites vers MyGUI
MyGUI::KeyCode MyGUIManager::convertOgreKeyToMyGUI(OgreBites::Keycode ogreKey) {
    // Mapping des touches principales disponibles dans OgreBites
    switch (ogreKey) {
        case OgreBites::SDLK_ESCAPE: return MyGUI::KeyCode::Escape;
        case OgreBites::SDLK_RETURN: return MyGUI::KeyCode::Return;
        case OgreBites::SDLK_SPACE: return MyGUI::KeyCode::Space;
        case 8: return MyGUI::KeyCode::Backspace; // AJOUT: touche Backspace (code ASCII 8)
        case OgreBites::SDLK_DELETE: return MyGUI::KeyCode::Delete;
        case OgreBites::SDLK_LEFT: return MyGUI::KeyCode::ArrowLeft;
        case OgreBites::SDLK_RIGHT: return MyGUI::KeyCode::ArrowRight;
        case OgreBites::SDLK_UP: return MyGUI::KeyCode::ArrowUp;
        case OgreBites::SDLK_DOWN: return MyGUI::KeyCode::ArrowDown;
        case OgreBites::SDLK_HOME: return MyGUI::KeyCode::Home;
        case OgreBites::SDLK_END: return MyGUI::KeyCode::End;
        case OgreBites::SDLK_LSHIFT: return MyGUI::KeyCode::LeftShift;
        
        // Touches de fonction (si disponibles)
        case OgreBites::SDLK_F1: return MyGUI::KeyCode::F1;
        case OgreBites::SDLK_F2: return MyGUI::KeyCode::F2;
        case OgreBites::SDLK_F3: return MyGUI::KeyCode::F3;
        case OgreBites::SDLK_F4: return MyGUI::KeyCode::F4;
        case OgreBites::SDLK_F5: return MyGUI::KeyCode::F5;
        case OgreBites::SDLK_F6: return MyGUI::KeyCode::F6;
        case OgreBites::SDLK_F7: return MyGUI::KeyCode::F7;
        case OgreBites::SDLK_F8: return MyGUI::KeyCode::F8;
        case OgreBites::SDLK_F9: return MyGUI::KeyCode::F9;
        case OgreBites::SDLK_F10: return MyGUI::KeyCode::F10;
        case OgreBites::SDLK_F11: return MyGUI::KeyCode::F11;
        case OgreBites::SDLK_F12: return MyGUI::KeyCode::F12;
        
        default: return MyGUI::KeyCode::None;
    }
}

// Conversion des boutons de souris OgreBites vers MyGUI
MyGUI::MouseButton MyGUIManager::convertOgreMouseButtonToMyGUI(unsigned char ogreButton) {
    switch (ogreButton) {
        case 1: return MyGUI::MouseButton::Left;    // Left button
        case 2: return MyGUI::MouseButton::Middle;  // Middle button  
        case 3: return MyGUI::MouseButton::Right;   // Right button
        default: return MyGUI::MouseButton::None;
    }
}

// Méthodes d'injection corrigées avec gestion moderne de MyGUI
bool MyGUIManager::injectKeyPress(const OgreBites::KeyboardEvent& evt) {
    MyGUI::KeyCode myguiKey = convertOgreKeyToMyGUI(evt.keysym.sym);
    MyGUI::Char text = 0;
    
    // Pour les caractères imprimables, utiliser le caractère Unicode
    if (evt.keysym.sym >= 32 && evt.keysym.sym < 127) {
        text = static_cast<MyGUI::Char>(evt.keysym.sym);
    }
    
    // Utiliser InputManager au lieu de Gui (méthode dépréciée)
    return MyGUI::InputManager::getInstance().injectKeyPress(myguiKey, text);
}

bool MyGUIManager::injectKeyRelease(const OgreBites::KeyboardEvent& evt) {
    MyGUI::KeyCode myguiKey = convertOgreKeyToMyGUI(evt.keysym.sym);
    return MyGUI::InputManager::getInstance().injectKeyRelease(myguiKey);
}

bool MyGUIManager::injectMousePress(const OgreBites::MouseButtonEvent& evt) {
    MyGUI::MouseButton myguiButton = convertOgreMouseButtonToMyGUI(evt.button);
    return MyGUI::InputManager::getInstance().injectMousePress(evt.x, evt.y, myguiButton);
}

bool MyGUIManager::injectMouseRelease(const OgreBites::MouseButtonEvent& evt) {
    MyGUI::MouseButton myguiButton = convertOgreMouseButtonToMyGUI(evt.button);
    return MyGUI::InputManager::getInstance().injectMouseRelease(evt.x, evt.y, myguiButton);
}

bool MyGUIManager::injectMouseMove(const OgreBites::MouseMotionEvent& evt) {
    return MyGUI::InputManager::getInstance().injectMouseMove(evt.x, evt.y, 0);
}

//A FAIRE *************************************************************************************************************
void MyGUIManager::onViewScores(MyGUI::Widget* sender) {
    // Créer interface d'affichage des scores
}

void MyGUIManager::onViewLeaderboard(MyGUI::Widget* sender) {
    // Créer interface du classement
}

void MyGUIManager::clearInterface() {
    // Détruire les widgets du layout si présents
    for (auto* w : mLoadedLayoutWidgets) {
        if (w) MyGUI::Gui::getInstance().destroyWidget(w);
    }
    mLoadedLayoutWidgets.clear();

    if (!mGUI) {
        mMainPanel = nullptr;
        backgroundWidget = nullptr;
        return;
    }
    if (mMainPanel) {
        try {
            if (MyGUI::Gui::getInstancePtr()) {
                MyGUI::Gui::getInstance().destroyWidget(mMainPanel);
            }
        } catch (const std::exception& e) {
            std::cerr << "Error destroying widget: " << e.what() << std::endl;
        }
        mMainPanel = nullptr;
        backgroundWidget = nullptr;
        mUsernameEdit = nullptr;
        mPasswordEdit = nullptr;
        mStatusText = nullptr;
        mScoreDisplay = nullptr;
        mFrameDisplay = nullptr;
        mPinsInput = nullptr;
        mThrowButton = nullptr;
    }
}

void MyGUIManager::updateGameDisplay() {
    const GameScore& game = mBowlingLogic->getCurrentGame();
    
    // Afficher le score actuel
    std::string scoreText = "Score: " + std::to_string(game.totalScore);
    mScoreDisplay->setCaption(scoreText);
    
    // Afficher la frame actuelle
    std::string frameText = "Frame: " + std::to_string(mBowlingLogic->getCurrentFrame() + 1) + 
                        "/5, Lancer: " + std::to_string(mBowlingLogic->getCurrentThrow() + 1);
    mFrameDisplay->setCaption(frameText);
}

void MyGUIManager::showGameResult() {
    const GameScore& game = mBowlingLogic->getCurrentGame();
    std::string result = "Partie terminée!\nScore final: " + std::to_string(game.totalScore);
    
    // Créer une popup de résultat
    auto popup = mGUI->createWidget<MyGUI::Window>("WindowCSX", 
        MyGUI::IntCoord(400, 300, 300, 150), MyGUI::Align::Default, "Popup");
    popup->setCaption("Résultat");
    //popup->setModal(true);
    
    auto text = popup->createWidget<MyGUI::TextBox>("TextBox",
        MyGUI::IntCoord(20, 30, 260, 60), MyGUI::Align::Default);
    text->setCaption(result);
    text->setTextAlign(MyGUI::Align::Center);
    
    auto okBtn = popup->createWidget<MyGUI::Button>("Button",
        MyGUI::IntCoord(110, 100, 80, 25), MyGUI::Align::Default);
    okBtn->setCaption("OK");
    okBtn->eventMouseButtonClick += MyGUI::newDelegate(this, &MyGUIManager::onOkGameResultClicked);
}

void MyGUIManager::onOkGameResultClicked(MyGUI::Widget* sender) {
    if (sender && sender->getParent()) {
        MyGUI::Widget* popup = sender->getParent();
        MyGUI::Gui::getInstance().destroyWidget(popup);
    }
    createGameMenu();
}

