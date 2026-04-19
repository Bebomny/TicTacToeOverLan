#include "ReplayManager.h"

#include <fstream>

#include "../common/Utils.h"

void ReplayManager::saveReplay(const std::string &filename, const BoardData &boardData, const std::vector<Player> &players, const std::vector<Move> &moveHistory) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::printf("[ReplayManager] Failed to open %s\n", filename.c_str());
        return;
    }

    //Board settings
    file.write(reinterpret_cast<const char*>(&boardData.boardSize), sizeof(uint8_t));
    file.write(reinterpret_cast<const char*>(&boardData.winConditionLength), sizeof(uint8_t));

    //Players
    size_t playerCount = players.size();
    file.write(reinterpret_cast<const char*>(&playerCount), sizeof(size_t));
    file.write(reinterpret_cast<const char*>(players.data()), playerCount * sizeof(Player));

    //Move history
    size_t moveCount = moveHistory.size();
    file.write(reinterpret_cast<const char*>(&moveCount), sizeof(size_t));
    file.write(reinterpret_cast<const char*>(moveHistory.data()), moveCount * sizeof(Move));

    file.close();
    std::printf("[ReplayManager] Saved replay file at %s\n", filename.c_str());
}


bool ReplayManager::loadReplay(const std::string &filename, BoardData &outBoardData, std::vector<Player> &outPlayers, std::vector<Move> &outMoveHistory) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::printf("[ReplayManager] Failed to open %s\n", filename.c_str());
        return false;
    }

    //Board settings
    file.read(reinterpret_cast<char*>(&outBoardData.boardSize), sizeof(uint8_t));
    file.read(reinterpret_cast<char*>(&outBoardData.winConditionLength), sizeof(uint8_t));
    Utils::initializeGameBoard(outBoardData);

    // Players
    size_t playerCount = 0;
    file.read(reinterpret_cast<char*>(&playerCount), sizeof(size_t));
    outPlayers.resize(playerCount);
    file.read(reinterpret_cast<char*>(outPlayers.data()), playerCount * sizeof(Player));

    //Move history
    size_t moveCount = 0;
    file.read(reinterpret_cast<char*>(&moveCount), sizeof(size_t));
    outMoveHistory.resize(moveCount);
    file.read(reinterpret_cast<char*>(outMoveHistory.data()), moveCount * sizeof(Move));

    file.close();
    std::printf("[ReplayManager] Replay loaded from %s\n", filename.c_str());
    return true;
}
