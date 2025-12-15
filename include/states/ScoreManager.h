#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <vector>
#include <memory>
#include <array> 
#include <OgreOverlay.h>
#include <OgreOverlayManager.h>
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTextAreaOverlayElement.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include "../utils/BowlingLogic.h"


class ScoreManager {
    private:
        ScoreManager();
        ~ScoreManager();
        
        static ScoreManager* mInstance;

        // Constante pour le nombre maximum de lancers possibles dans une partie (10 frames * 2 lancers + 3 pour la 10e frame max)
        static const int MAX_ROLLS = 21; 
        
        // Éléments d'interface pour l'affichage du score
        Ogre::Overlay* mScoreOverlay;
        Ogre::OverlayContainer* mScoreContainer;
        Ogre::TextAreaOverlayElement* mScoreText;

        BowlingLogic* bowlingLogic;
        
    public:
        static ScoreManager* getInstance();
        
        void initialize();
        
        // Enregistre le nombre de quilles abattues pour le lancer actuel
        void recordRoll(int pins);
        
        void resetScore();
        
        int getCurrentScore() const;
        
        void updateScoreDisplay();

};

#endif 

