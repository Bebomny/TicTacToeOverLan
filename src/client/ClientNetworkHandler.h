#ifndef TICTACTOEOVERLAN_CLIENTNETWORKHANDLER_H
#define TICTACTOEOVERLAN_CLIENTNETWORKHANDLER_H
#include <chrono>

#include "NetworkManager.h"

struct ClientGameState;

/**
 * @brief Connection handshake states.
 * <br> Tracks the progress of establishing a connection with the server.
 */
enum class SetupPhase : uint8_t {
    DISCONNECTED,
    CONN_ESTABLISHED,
    SETTING_UP,
    CONNECTED,
};

enum class RequestedScreen : uint8_t {
    MAIN_MENU,
    GAME_ROOM,
    ACTIVE_GAME,
    REPLAY_GAME
};

enum class NetworkMatchState {
    NOT_IN_MATCH,
    IN_GAME_ROOM,
    ACTIVE_GAME
};

class ClientNetworkHandler {
private:
    NetworkManager networkManager {};
    ClientGameState& gameState;

    std::function<void(RequestedScreen)> screenChangeRequest;

    bool isHost = false;
    int32_t initialToken;
    int32_t authToken = -1;
    std::string serverAddress;
    std::string serverPort;

    SetupPhase setupPhase = SetupPhase::DISCONNECTED;
    NetworkMatchState matchState = NetworkMatchState::NOT_IN_MATCH;

public:
    ClientNetworkHandler(ClientGameState& state) : gameState(state) {
        initialToken = std::chrono::high_resolution_clock::now().time_since_epoch().count() / 1000000000;
        std::printf(ANSI_CYAN "[GameClient] Initial token %d\n", initialToken);
    };

    //setters
    void setHostState(const bool isHosting) {
        this->isHost = isHosting;
    }
    void setOnRequestScreenChange(const std::function<void(RequestedScreen screen)> &callback) {
        this->screenChangeRequest = callback;
    }

    //getters
    const bool& getIsHost() const {
        return this->isHost;
    }
    const std::string& getServerAddress() const {
        return serverAddress;
    }
    const std::string& getServerPort() const {
        return serverPort;
    }
    const int32_t& getInitialToken() const {
        return initialToken;
    }
    const int32_t& getAuthToken() const {
        return authToken;
    }
    const SetupPhase& getSetupPhase() const {
        return setupPhase;
    }
    const NetworkMatchState& getMatchState() const {
        return matchState;
    }
    const ConnectionPhase& getConnectionPhase() const {
        return networkManager.conPhase;
    }

    /**
     * @brief Initiates connection to the server (local or remote).
     */
    void connectAndSetup(const std::string &serverAddress, const std::string &serverPort);

    /**
     * @brief Disconnects from the server and resets networking state.
     */
    void disconnect();

    /**
     * @breif Sends a request to the server to bring all the players to the Game Room
     */
    void sendBackToGameRoomRequest();

    /**
     * @brief Sends a request to the server to change game rules (Waiting Room Phase).
     *
     * @param newBoardSize The requested grid dimension.
     * @param newWinConditionLength The number of tokens in a row needed to win.
     */
    void requestBoardSettingsUpdate(uint8_t newBoardSize, uint8_t newWinConditionLength);

    /**
     * @brief Sends a start request packet to the server.
     *
     * @param newGame If true, resets player wins and data on the server.
     */
    void startGame(bool newGame);

    /**
     * @brief Transmits a move action to the server.
     *
     * @param posX Grid X coordinate.
     * @param posY Grid Y coordinate.
     */
    void sendMove(uint8_t posX, uint8_t posY);

    /**
     * @brief Processes game logic (network packets, state transitions).
     */
    void update();

private:
    /**
     * @brief Processes the SERVER_HELLO packet.
     *
     * @param packet The parsed ServeHelloPacket packet
     */
    void handleServerHelloPacket(const ServerHelloPacket *packet);

    /**
     * @brief Processes the SETUP_ACK packet.
     *
     * @param packet The parsed SetupAckPacket packet
     */
    void handleSetupAckPacket(const SetupAckPacket *packet);

    /**
     * @brief Processes the NEW_PLAYER_JOIN packet.
     *
     * @param packet The parsed NewPlayerJoinPacket packet
     */
    void handleNewPlayerJoinPacket(const NewPlayerJoinPacket *packet);

    /**
     * @brief Processes the SETTINGS_UPDATE packet.
     *
     * @param packet The parsed SettingsUpdatePacket packet
     */
    void handleSettingsUpdatePacket(const SettingsUpdatePacket *packet);

    /**
     * @brief Processes the PLAYER_DISCONNECTED packet.
     *
     * @param packet The parsed PlayerDisconnectedPacket packet
     */
    void handlePlayerDisconnectedPacket(const PlayerDisconnectedPacket *packet);

    /**
     * @brief Processes the GAME_START packet.
     *
     * @param packet The parsed GameStartPacket packet
     */
    void handleGameStartPacket(const GameStartPacket *packet);

    /**
     * @brief Processes the BOARD_STATE_UPDATE packet.
     *
     * @param packet The parsed BoardStateUpdatePacket packet
     */
    bool handleBoardStateUpdatePacket(const BoardStateUpdatePacket *packet);

    /**
     * @brief Processes the GAME_END packet.
     *
     * @param packet The parsed GameEndPacket packet
     */
    void handleGameEndPacket(const GameEndPacket *packet);
};


#endif //TICTACTOEOVERLAN_CLIENTNETWORKHANDLER_H