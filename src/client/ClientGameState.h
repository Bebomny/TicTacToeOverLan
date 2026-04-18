#ifndef TICTACTOEOVERLAN_CLIENTGAMESTATE_H
#define TICTACTOEOVERLAN_CLIENTGAMESTATE_H
#include <cstdint>
#include <string>

#include "../common/GameDefinitions.h"

struct ClientGameState {
    uint8_t localPlayerId = 0;
    std::string localPlayerName = "Player";
    PieceType localPieceType = PieceType::EMPTY;

    //Current Match state
    BoardData boardData {
        {},
        3,
        3,
        1,
        1,
        0
    };
    std::vector<Player> players;

    //Move histtory
    std::vector<Move> moves;

    //End Game State
    FinishReason finishReason = FinishReason::NONE;
    Player gameEndPlayer {};

    /**
     * @brief Checks whether it's currently the local players turn
     *
     * @return true if it's the local players turn, false otherwise
     */
    bool isMyTurn() const {return boardData.actingPlayerId == localPlayerId;};

    /**
     * @brief Get the player count from the players vector
     *
     * @return the player count
     */
    uint8_t getPlayerCount() const {return static_cast<uint8_t>(players.size());};

    /**
     * @brief resets the object state back to defaults
     */
    void resetState() {
        *this = ClientGameState{};
    }
};

#endif //TICTACTOEOVERLAN_CLIENTGAMESTATE_H