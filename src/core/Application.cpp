#include "../../include/core/Application.h"
#include "../../include/managers/PhysicsManager.h"
#include "../../include/objects/BowlingLane.h"
#include "../../include/core/GameManager.h"
#include "../../include/managers/AudioManager.h" 

Application::Application()
    : OgreBites::ApplicationContext("Crazy Bowling !!!"),
      scene(nullptr),
      camera(nullptr),
      cameraNode(nullptr),
      overlaySystem(nullptr)
{}

Application::~Application(){
    AudioManager::getInstance()->shutdown();
}

void Application::setup(){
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

    camera->setNearClipDistance(1);

    // Configuration du viewport
    Ogre::Viewport* vp = getRenderWindow()->addViewport(camera);
    vp->setBackgroundColour(Ogre::ColourValue(0.2, 0.2, 0.2));
    if (vp) {
        vp->setOverlaysEnabled(true);
        camera->setAspectRatio(Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));
        Ogre::LogManager::getSingleton().logMessage("Overlays activés pour le viewport.");
    } else {
        Ogre::LogManager::getSingleton().logError("Impossible de récupérer le viewport.");
    }


    // Initialisation de l'AudioManager AVANT GameManager
    if (!AudioManager::getInstance()->initialize()) {
        OGRE_EXCEPT(Ogre::Exception::ERR_INTERNAL_ERROR, "Impossible d'initialiser AudioManager (FMOD)", "Application::setup");
    }

    // Configuration de la physique AVANT la création de la scène
    setupPhysics();

    // Configurer l'input
    root->addFrameListener(this);

    // Ajout des overlays (géré par AimingSystem et ScoreManager maintenant)
    overlaySystem = Ogre::OverlaySystem::getSingletonPtr();
    scene->addRenderQueueListener(overlaySystem);

    // Création de la scène
    createScene();

    // Initialisation du gestionnaire de jeu (qui initialisera les autres systèmes)
    GameManager::getInstance()->initialize(scene, camera, ball.get(), lane.get());

    ui = new MyGUIManager();
    ui->initialize(getRenderWindow(), scene, GameManager::getInstance()->getPlayerManager(), GameManager::getInstance());
    ui->createMainMenu();
}

void Application::createScene(){
    scene->setAmbientLight(Ogre::ColourValue(1, 1, 1));

    Ogre::SceneNode* lightNode = scene->getRootSceneNode()->createChildSceneNode();
    Ogre::Light* light = scene->createLight("MainLight");
    light->setType(Ogre::Light::LT_DIRECTIONAL);
    lightNode->attachObject(light);
    lightNode->setDirection(Ogre::Vector3(0.5, -1, -0.8).normalisedCopy());
    light->setDiffuseColour(1.0, 1.0, 0.9);
    light->setSpecularColour(0.8, 0.8, 0.7);

    Ogre::SceneNode* pinLightNode = scene->getRootSceneNode()->createChildSceneNode();
    Ogre::Light* pinLight = scene->createLight("PinLight");
    pinLight->setType(Ogre::Light::LT_SPOTLIGHT);
    pinLightNode->attachObject(pinLight);
    pinLightNode->setPosition(0, 10, 18);
    pinLightNode->setDirection(0, -1, 0);
    pinLight->setSpotlightRange(Ogre::Degree(45), Ogre::Degree(60), 0.9f);
    pinLight->setDiffuseColour(0.7, 0.7, 0.5);

    lane = std::make_unique<BowlingLane>(scene);
    lane->create(Ogre::Vector3(0.0f, 0.0f, 0.0f));

    ball = std::make_unique<BowlingBall>(scene, "BowlingBall.mesh");
    Ogre::Vector3 ballPosition(0.0f, ball->getRadius() + 0.01f, 7.0f);
    ball->create(ballPosition);
    Ogre::LogManager::getSingleton().logMessage("Boule créée à la position : " + Ogre::StringConverter::toString(ballPosition));
}

void Application::setupPhysics(){
    PhysicsManager::getInstance()->initialize(scene);

    // Activer ou desactiver le debugDrawer 
    PhysicsManager::getInstance()->toggleDebugDrawing();
}

bool Application::frameRenderingQueued(const Ogre::FrameEvent& evt){
    AudioManager::getInstance()->update();

    GameManager::getInstance()->update(evt.timeSinceLastFrame);

    PhysicsManager::getInstance()->update(evt.timeSinceLastFrame);

    // Continuer le rendu
    if (GameManager::getInstance()->isShutdownRequested()) {
        getRoot()->queueEndRendering();
        return false;
    }
    return OgreBites::ApplicationContext::frameRenderingQueued(evt);
}

// --- Gestion des entrées --- 

bool Application::keyPressed(const OgreBites::KeyboardEvent& evt){
    // Touche Escape pour quitter l'application
    if (evt.keysym.sym == OgreBites::SDLK_ESCAPE){
        getRoot()->queueEndRendering();
        return true;
    }

    // PRIORITÉ ABSOLUE À L'UI MyGUI
    // Si l'UI gère l'événement, on ne le transmet PAS au GameManager
    if (ui && ui->injectKeyPress(evt)) {
        return true; // L'UI a géré l'événement, on s'arrête ici
    }
    
    // VÉRIFICATION STRICTE : Ne transmettre au GameManager QUE si on est en jeu
    // Vérifier l'état de MyGUI pour bloquer les touches dans les menus
    if (ui) {
        GameState currentUIState = ui->getCurrentState();
        
        // Bloquer TOUTES les touches de jeu si on n'est PAS en état PLAYING
        if (currentUIState != GameState::PLAYING) {
            // On est dans un menu (MAIN_MENU, LOGIN, REGISTER, GAME_MENU, etc.)
            // Ne PAS transmettre au GameManager
            return true; // Consommer l'événement sans le traiter
        }
    }
    
    // Transmission au GameManager SEULEMENT si on est en état PLAYING
    if (GameManager::getInstance()->handleKeyPress(evt)) {
        return true;
    }

    return true;
}

bool Application::keyReleased(const OgreBites::KeyboardEvent& evt){
    if (ui && ui->injectKeyRelease(evt)) {
        return true;
    }
    if (GameManager::getInstance()->handleKeyRelease(evt)) {
        return true;
    }
    return true;
}

bool Application::mousePressed(const OgreBites::MouseButtonEvent& evt) {
    if (ui && ui->injectMousePress(evt)) {
        return true;
    }
    if (GameManager::getInstance()->handleMousePress(evt)) {
        return true;
    }
    return true;
}

bool Application::mouseMoved(const OgreBites::MouseMotionEvent& evt) {
    if (ui && ui->injectMouseMove(evt)) {
        return true;
    }
    if (GameManager::getInstance()->handleMouseMove(evt)) {
        return true;
    }
    return true;
}

bool Application::mouseReleased(const OgreBites::MouseButtonEvent& evt) {
    if (ui && ui->injectMouseRelease(evt)) {
        return true;
    }
    if (GameManager::getInstance()->handleMouseRelease(evt)) {
        return true;
    }
    return true;
}

// Surcharge pour gérer la fermeture de la fenêtre
void Application::windowClosed(Ogre::RenderWindow* rw) {
    getRoot()->queueEndRendering();
    OgreBites::ApplicationContext::windowClosed(rw);
}

// Surcharge pour la fermeture de l'application
// void Application::shutdown() {
//     AudioManager::getInstance()->shutdown();
//     OgreBites::ApplicationContext::shutdown();
// }

