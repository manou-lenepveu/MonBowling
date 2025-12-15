#include "../../include/managers/PlayerManager.h"
#include <algorithm>

PlayerManager::PlayerManager(const std::string& filename) 
    : currentPlayer(nullptr), dataFile(filename) {
    loadPlayers();
}

PlayerManager::~PlayerManager() {
    savePlayers();
}

// Créer un compte
bool PlayerManager::createAccount(const std::string& username, const std::string& password) {
    if (players.find(username) != players.end()) {
        return false; // Utilisateur existe déjà
    }
    players.emplace(username, Player(username, password));
    savePlayers(); // Sauvegarder immédiatement
    return true;
}

bool PlayerManager::registerUser(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) return false;
    if (players.count(username) > 0) return false; 

    players[username] = Player(username, password);
    savePlayers(); // Sauvegarder immédiatement
    return true;
}

// Connexion
bool PlayerManager::login(const std::string& username, const std::string& password) {
    auto it = players.find(username);
    if (it != players.end() && it->second.getPassword() == password) {
        currentPlayer = &it->second;
        return true;
    }
    return false;
}

// Déconnexion
void PlayerManager::logout() {
    currentPlayer = nullptr;
}

// Joueur actuel
Player* PlayerManager::getCurrentPlayer() { return currentPlayer; }

// Sauvegarder une partie
void PlayerManager::saveGame(const GameScore& score) {
    if (currentPlayer) {
        currentPlayer->addGame(score);
        savePlayers();
    }
}

// Obtenir le classement
std::vector<std::pair<std::string, int>> PlayerManager::getLeaderboard() {
    std::vector<std::pair<std::string, int>> leaderboard;
    for (const auto& pair : players) {
        leaderboard.push_back({pair.first, pair.second.getBestScore()});
    }
    std::sort(leaderboard.begin(), leaderboard.end(), 
            [](const auto& a, const auto& b) { return a.second > b.second; });
    return leaderboard;
}

void PlayerManager::loadPlayers() {
    std::ifstream file(dataFile);
    if (!file.is_open()) return;
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string username, password;
        int bestScore, gamesPlayed;
        
        if (iss >> username >> password >> bestScore >> gamesPlayed) {
            Player player(username, password);
            // Charger l'historique des parties si nécessaire
            players.emplace(username, player);
        }
    }
    file.close();
}

void PlayerManager::savePlayers() {
    std::ofstream file(dataFile);
    if (!file.is_open()) return;
    
    for (const auto& pair : players) {
        const Player& player = pair.second;
        file << player.getUsername() << " " 
            << player.getPassword() << " "
            << player.getBestScore() << " "
            << player.getGamesPlayed() << std::endl;
    }
    file.close();
}
