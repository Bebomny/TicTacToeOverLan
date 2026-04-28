#ifndef TICTACTOEOVERLAN_REPLAYMANAGER_H
#define TICTACTOEOVERLAN_REPLAYMANAGER_H
#include <string>

#include "../common/GameDefinitions.h"

struct ReplayMetadata {
    std::string filename;
    uint8_t boardSize;
    std::vector<Player> players;
    size_t moveCount;
};

class ReplayManager {
public:
    /**
     * @brief iterates a chosen directory in search of replay files
     *
     * @param directory the directory to find replays in
     * @param outFilenames if found the filenames found in the specified directory
     * @return whether any replays were found in the specified directory
     */
    static bool findReplays(const std::string& directory, std::vector<ReplayMetadata>& outReplaysMetadata);


    static void saveReplay(const std::string& filename, const BoardData& boardData,
                           const std::vector<Player>& players, const std::vector<Move>& moveHistory);

    static bool loadReplay(const std::string& filename, BoardData& outBoardData,
                           std::vector<Player>& outPlayers, std::vector<Move>& outMoveHistory);
};


#endif //TICTACTOEOVERLAN_REPLAYMANAGER_H