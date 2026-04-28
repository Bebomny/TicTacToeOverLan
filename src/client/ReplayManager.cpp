#include "ReplayManager.h"

#include <filesystem>
#include <fstream>

#include "../common/Utils.h"

namespace fs = std::filesystem;

bool ReplayManager::findReplays(const std::string &directory, std::vector<ReplayMetadata>& outReplaysMetadata) {
    std::printf(ANSI_CYAN "[ReplayManager] Looking for replays in %s\n" ANSI_RESET, directory.c_str());
    try {
        if (!fs::exists(directory) || !fs::is_directory(directory)) {
            std::printf(ANSI_RED "[ReplayManager] Directory %s does not exist\n" ANSI_RESET, directory.c_str());
            return false;
        }

        outReplaysMetadata.clear();
        for (const auto& entry : fs::directory_iterator(directory)) {
            if (!entry.is_regular_file() || entry.path().extension() != ".replay") {
                continue;
            }

            std::ifstream file(entry.path().string(), std::ios::binary);
            if (!file) continue;

            //We only load the metadata here, skipping the moves, so it doesn't load all of them at once
            ReplayMetadata metadata;
            metadata.filename = entry.path().filename().string();

            //Game settings
            uint8_t winConditionLength;
            file.read(reinterpret_cast<char*>(&metadata.boardSize), sizeof(uint8_t));
            file.read(reinterpret_cast<char*>(&winConditionLength), sizeof(uint8_t));

            //Players
            size_t playerCount = 0;
            file.read(reinterpret_cast<char*>(&playerCount), sizeof(size_t));

            if (playerCount > 0 && playerCount < 6) {
                metadata.players.resize(playerCount);
                file.read(reinterpret_cast<char*>(metadata.players.data()), playerCount * sizeof(Player));
            }

            //Move count
            file.read(reinterpret_cast<char*>(&metadata.moveCount), sizeof(size_t));

            file.close();
            outReplaysMetadata.push_back(metadata);

        }

        std::printf(ANSI_GREEN "[ReplayManager] Found and loaded %llu replays.\n" ANSI_RESET, outReplaysMetadata.size());
        return true;
    } catch (const fs::filesystem_error& e) {
        std::printf(ANSI_RED "[ReplayManager] Failed to load replays from %s with error: %s\n" ANSI_RESET, directory.c_str(), e.what());
        return false;
    }
}

void ReplayManager::saveReplay(const std::string &filename, const BoardData &boardData, const std::vector<Player> &players, const std::vector<Move> &moveHistory) {
    fs::path filePath(filename);
    if (filePath.has_parent_path()) {
        fs::create_directories(filePath.parent_path());
    }

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::printf(ANSI_RED "[ReplayManager] Failed to open %s\n" ANSI_RESET, filename.c_str());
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
    std::printf(ANSI_GREEN "[ReplayManager] Saved replay file at %s\n" ANSI_RESET, filename.c_str());
}


bool ReplayManager::loadReplay(const std::string &filename, BoardData &outBoardData, std::vector<Player> &outPlayers, std::vector<Move> &outMoveHistory) {
    std::ifstream file("replays/" + filename, std::ios::binary);
    if (!file.is_open()) {
        std::printf(ANSI_RED "[ReplayManager] Failed to open %s\n" ANSI_RESET, filename.c_str());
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
    std::printf(ANSI_GREEN "[ReplayManager] Replay loaded from %s\n" ANSI_RESET, filename.c_str());
    return true;
}
