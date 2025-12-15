#ifndef BOWLINGLOGIC_H
#define BOWLINGLOGIC_H

#include "../objects/Player.h"

class BowlingLogic {
    private:
        GameScore currentGame;
        int currentFrame;
        int currentThrow;
        bool gameFinished;
        std::vector<int> rolls; 
        const int MAX_FRAMES = 5;
        
    public:
        BowlingLogic();
        
        void startNewGame() ;
        
        // Enregistrer un lancer
        bool recordThrow(int pins);
        
        const GameScore& getCurrentGame() const ;
        bool isGameFinished() const ;
        int getCurrentFrame() const ;
        int getCurrentThrow() const ;
        bool isFrameFinished() const;
        void handleLastFrame(int pins);
        int sumBalls(int startFrameIndex, int startThrowIndex, int count) const;
        int strikeBonus(int frameIndex) const;
        int spareBonus(int frameIndex) const;
        
    private:
        void handleTenthFrame(int pins);
        
        void calculateFinalScore();
};

#endif