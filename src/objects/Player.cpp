#include "../../include/objects/Player.h"

Player::Player() : username(""), password(""), bestScore(0), gamesPlayed(0) {}

Player::Player(const std::string& name, const std::string& pass) 
            : username(name), password(pass), bestScore(0), gamesPlayed(0) {}
        
// Getters
const std::string& Player::getUsername() const { return username; }
const std::string& Player::getPassword() const { return password; }
int Player::getBestScore() const { return bestScore; }
int Player::getGamesPlayed() const { return gamesPlayed; }
const std::vector<GameScore>& Player::getGameHistory() const { return gameHistory; }

// Ajouter une partie
void Player::addGame(const GameScore& score) {
    gameHistory.push_back(score);
    gamesPlayed++;
    if (score.totalScore > bestScore) {
        bestScore = score.totalScore;
    }
}

// Moyenne des scores
float Player::getAverageScore() const {
    if (gamesPlayed == 0) return 0.0f;
    int total = 0;
    for (const auto& game : gameHistory) {
        total += game.totalScore;
    }
    return static_cast<float>(total) / gamesPlayed;
}