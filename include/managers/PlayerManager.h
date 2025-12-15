#ifndef PLAYERMANAGER_H
#define PLAYERMANAGER_H

#include "../objects/Player.h"
#include <fstream>
#include <sstream>

class PlayerManager {
    private:
        std::map<std::string, Player> players;
        Player* currentPlayer;
        std::string dataFile;
        
    public:
        PlayerManager(const std::string& filename = "players.dat");
        
        ~PlayerManager();
        
        // Créer un compte
        bool createAccount(const std::string& username, const std::string& password);
        bool registerUser(const std::string& username, const std::string& password);
        
        // Connexion
        bool login(const std::string& username, const std::string& password);
        
        // Déconnexion
        void logout();
        
        // Joueur actuel
        Player* getCurrentPlayer();
        
        // Sauvegarder une partie
        void saveGame(const GameScore& score);

        std::vector<std::pair<std::string, int>> getLeaderboard();
        
    private:
        void loadPlayers();
        void savePlayers();
};

#endif 