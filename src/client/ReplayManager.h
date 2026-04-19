#ifndef TICTACTOEOVERLAN_REPLAYMANAGER_H
#define TICTACTOEOVERLAN_REPLAYMANAGER_H
#include <string>

#include "../common/GameDefinitions.h"

class ReplayManager {
public:
    void saveReplay(const std::string& filename, const BoardData& boardData,
        const std::vector<Player>& players, const std::vector<Move>& moveHistory);

    bool loadReplay(const std::string& filename, BoardData& outBoardData,
        std::vector<Player>& outPlayers, std::vector<Move>& outMoveHistory);
};


#endif //TICTACTOEOVERLAN_REPLAYMANAGER_H