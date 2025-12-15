#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>
#include <map>

struct GameScore {
    std::vector<int> frames; // 10 frames, chaque frame peut avoir 1-2 lancers
    std::vector<std::vector<int>> throws; // Détail des lancers par frame
    int totalScore;
    std::string date;
    
    GameScore() : totalScore(0) {
        frames.resize(10, 0);
        throws.resize(10);
    }
};

class Player {
    private:
        std::string username;
        std::string password; // En production, utiliser un hash
        std::vector<GameScore> gameHistory;
        int bestScore;
        int gamesPlayed;
        
    public:
        Player(); 
        Player(const std::string& name, const std::string& pass);
        
        // Getters
        const std::string& getUsername() const;
        const std::string& getPassword() const;
        int getBestScore() const;
        int getGamesPlayed() const;
        const std::vector<GameScore>& getGameHistory() const;
        
        // Ajouter une partie
        void addGame(const GameScore& score);
        
        // Moyenne des scores
        float getAverageScore() const;
        
};

#endif