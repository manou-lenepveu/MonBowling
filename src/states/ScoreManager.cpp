#include "../../include/states/ScoreManager.h"
#include <OgreStringConverter.h>
#include <vector>
#include <numeric>
#include <OgreLogManager.h>

ScoreManager* ScoreManager::mInstance = nullptr;

ScoreManager* ScoreManager::getInstance() {
    if (mInstance == nullptr) {
        mInstance = new ScoreManager();
    }
    return mInstance;
}

ScoreManager::ScoreManager()
    : mScoreOverlay(nullptr),
      mScoreContainer(nullptr),
      mScoreText(nullptr),
      bowlingLogic(new BowlingLogic()) {
    resetScore(); 
}

ScoreManager::~ScoreManager() {
    if (bowlingLogic) {
        delete bowlingLogic;
        bowlingLogic = nullptr;
    }
    if (mScoreOverlay) {
        Ogre::OverlayManager::getSingleton().destroy(mScoreOverlay);
    }
}

void ScoreManager::initialize() {
    Ogre::OverlayManager& overlayManager = Ogre::OverlayManager::getSingleton();
    
    mScoreOverlay = overlayManager.create("ScoreOverlay");
    
    // Création du conteneur pour l'affichage du score
    mScoreContainer = static_cast<Ogre::OverlayContainer*>(
        overlayManager.createOverlayElement("Panel", "ScoreContainer"));
    mScoreContainer->setMetricsMode(Ogre::GMM_PIXELS);
    mScoreContainer->setPosition(20, 20);  
    mScoreContainer->setDimensions(200, 30);
    
    // Création du texte pour l'affichage du score
    mScoreText = static_cast<Ogre::TextAreaOverlayElement*>(
        overlayManager.createOverlayElement("TextArea", "ScoreText"));
    mScoreText->setMetricsMode(Ogre::GMM_PIXELS);
    mScoreText->setPosition(0, 0);
    mScoreText->setDimensions(200, 30);
    mScoreText->setCharHeight(24);
    mScoreText->setFontName("Arial"); 
    mScoreText->setColour(Ogre::ColourValue::White);
    mScoreText->setCaption("Score: 0");
    
    // Ajout du texte au conteneur
    mScoreContainer->addChild(mScoreText);
    
    // Ajout du conteneur à l'overlay
    mScoreOverlay->add2D(mScoreContainer);
    
    // Affichage de l'overlay
    mScoreOverlay->setZOrder(100);
    mScoreOverlay->show();
    
    resetScore();
}

void ScoreManager::recordRoll(int pins) {
    if (bowlingLogic->recordThrow(pins)) { 
        updateScoreDisplay();
    } else {
        Ogre::LogManager::getSingleton().logMessage("ScoreManager: Impossible d'enregistrer le lancer.");
    }
}

void ScoreManager::resetScore() {
    bowlingLogic->startNewGame(); 
    if (mScoreText) {
        updateScoreDisplay();
    }
    Ogre::LogManager::getSingleton().logMessage("ScoreManager: Score reset.");
}

void ScoreManager::updateScoreDisplay() {
    if (mScoreText) {
        mScoreText->setCaption("Score: " + Ogre::StringConverter::toString(bowlingLogic->getCurrentGame().totalScore));
    }
}

int ScoreManager::getCurrentScore() const {
    return bowlingLogic->getCurrentGame().totalScore;
}
