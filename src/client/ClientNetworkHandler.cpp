#include "ClientNetworkHandler.h"

#include "GameClient.h"

void ClientNetworkHandler::connectAndSetup(const std::string &address, const std::string &port) {
    this->serverAddress = address;
    this->serverPort = port;

    printf(ANSI_CYAN "[GameClient] Connecting to a server at [%s, %s]...\n" ANSI_RESET,
        serverAddress.c_str(), serverPort.c_str());

    int conResult = networkManager.connectToServer(serverAddress, serverPort);
    if (conResult == 0 || conResult == 1) {
        this->matchState = NetworkMatchState::IN_GAME_ROOM;
    } else {
        this->matchState = NetworkMatchState::NOT_IN_MATCH;
        printf(ANSI_RED "[GameClient] Failed to connect at %s:%s...\n"
            ANSI_RESET, address.c_str(), port.c_str());
    }
}

void ClientNetworkHandler::disconnect() {
    this->networkManager.disconnect();
    this->setupPhase = SetupPhase::DISCONNECTED;
    this->matchState = NetworkMatchState::NOT_IN_MATCH;
    if (screenChangeRequest) {
        this->screenChangeRequest(RequestedScreen::MAIN_MENU);
    }
    this->gameState.resetState();
}

void ClientNetworkHandler::sendBackToGameRoomRequest() {
    BackToGameRoomPacket backPacket{};
    backPacket.playerId = gameState.localPlayerId;

    this->networkManager.sendPacket(PacketType::BACK_TO_GAME_ROOM, backPacket);
}

void ClientNetworkHandler::requestBoardSettingsUpdate(uint8_t newBoardSize, uint8_t newWinConditionLength) {
    SettingsChangeReqPacket changeReq{};
    changeReq.playerId = gameState.localPlayerId;
    changeReq.authToken = authToken;
    changeReq.newBoardSize = newBoardSize;
    changeReq.newWinConditionLength = newWinConditionLength;

    printf(
        ANSI_CYAN "[GameClient] Sending settings change request packet with [boardSize: %hhu, winLength: %hhu]\n"
        ANSI_RESET, newBoardSize, newWinConditionLength);
    this->networkManager.sendPacket(PacketType::SETTINGS_CHANGE_REQ, changeReq);
}

void ClientNetworkHandler::startGame(bool newGame) {
    printf(ANSI_CYAN "[GameClient] Sending Start Game Request!\n" ANSI_RESET);
    GameStartRequestPacket startReq{};
    startReq.requestingPlayerId = gameState.localPlayerId;
    startReq.newGame = newGame;

    this->networkManager.sendPacket(PacketType::GAME_START_REQ, startReq);
}

void ClientNetworkHandler::sendMove(uint8_t posX, uint8_t posY) {
    printf(ANSI_GREEN "[GameClient] Sending move packet with [x:%hhu, y:%hhu]]\n" ANSI_RESET, posX, posY);
    MoveRequestPacket moveReq{};
    moveReq.playerId = gameState.localPlayerId;
    moveReq.x = posX;
    moveReq.y = posY;
    moveReq.turn = gameState.boardData.turn;
    moveReq.piece = gameState.localPieceType;

    this->networkManager.sendPacket(PacketType::MOVE_REQ, moveReq);
}

void ClientNetworkHandler::update() {
    PacketHeader header{};
    std::vector<char> payload;

    while (networkManager.pollPacket(header, payload)) {
        //S2C packets: SERVER_HELLO[x], SETUP_ACK[x], NEW_PLAYER_JOIN[x], SETTINGS_UPDATE[x], PLAYER_DISCONNECTED[x], GAME_START[x], BOARD_STATE_UPDATE[x], BACK_TO_GAME_ROOM[x], GAME_END[x]
        switch (header.type) {
            default: {
                printf(ANSI_RED "[GameClient] Unknown packet received! Type: %hhd\n", header.type);
                break;
            }

            case PacketType::SERVER_HELLO: {
                printf(ANSI_CYAN "[GameClient] Got a Server Hello packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<ServerHelloPacket *>(payload.data());
                this->handleServerHelloPacket(packet);

                break;
            }

            case PacketType::SETUP_ACK: {
                printf(ANSI_CYAN "[GameClient] Got a SETUP_ACK packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<SetupAckPacket *>(payload.data());
                this->handleSetupAckPacket(packet);

                break;
            }

            case PacketType::NEW_PLAYER_JOIN: {
                printf(ANSI_CYAN "[GameClient] Got a NEW_PLAYER_JOIN packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<NewPlayerJoinPacket *>(payload.data());
                this->handleNewPlayerJoinPacket(packet);

                break;
            }

            case PacketType::SETTINGS_UPDATE: {
                printf(ANSI_CYAN "[GameClient] Got a SETTINGS_UPDATE packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<SettingsUpdatePacket *>(payload.data());
                this->handleSettingsUpdatePacket(packet);

                break;
            }

            case PacketType::PLAYER_DISCONNECTED: {
                printf(ANSI_CYAN "[GameClient] Got a PLAYER_DISCONNECTED packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<PlayerDisconnectedPacket *>(payload.data());
                this->handlePlayerDisconnectedPacket(packet);

                break;
            }

            case PacketType::GAME_START: {
                printf(ANSI_CYAN "[GameClient] Got a GAME_START packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<GameStartPacket *>(payload.data());
                this->handleGameStartPacket(packet);

                break;
            }
            case PacketType::BOARD_STATE_UPDATE: {
                printf(ANSI_CYAN "[GameClient] Got a BOARD_STATE_UPDATE packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<BoardStateUpdatePacket *>(payload.data());
                if (this->handleBoardStateUpdatePacket(packet)) break;

                break;
            }

            case PacketType::BACK_TO_GAME_ROOM: {
                printf(ANSI_CYAN "[GameClient] Got a BACK_TO_GAME_ROOM packet, going back.\n" ANSI_RESET);

                if (this->screenChangeRequest) {
                    this->screenChangeRequest(RequestedScreen::GAME_ROOM);
                }

                break;
            }

            case PacketType::GAME_END: {
                printf(ANSI_CYAN "[GameClient] Got a GAME_END packet!\n" ANSI_RESET);

                const auto *packet = reinterpret_cast<GameEndPacket *>(payload.data());
                this->handleGameEndPacket(packet);

                break;
            }
        }
    }
}

void ClientNetworkHandler::handleServerHelloPacket(const ServerHelloPacket *packet) {
    this->setupPhase = SetupPhase::SETTING_UP;
    gameState.localPlayerId = packet->playerId;
    printf(ANSI_CYAN "[GameClient] Assigned player ID: %hhu\n" ANSI_RESET, packet->playerId);

    // Send the SETUP_REQ packet
    SetupReqPacket setupReqPacket{};
    setupReqPacket.playerId = gameState.localPlayerId;
    memset(setupReqPacket.playerName, 0, MAX_PLAYER_NAME_LENGTH);
    strncpy(setupReqPacket.playerName, gameState.localPlayerName.c_str(), MAX_PLAYER_NAME_LENGTH - 1);
    setupReqPacket.initialToken = this->initialToken;
    setupReqPacket.isHost = this->isHost;

    printf(
        ANSI_CYAN "[GameClient] Sending SETUP_REQ packet with [pid:%hhu] [pName:%s] [initialToken:%d]\n"
        ANSI_RESET, gameState.localPlayerId, gameState.localPlayerName.c_str(), initialToken);
    networkManager.sendPacket<SetupReqPacket>(PacketType::SETUP_REQ, setupReqPacket);
    printf(ANSI_CYAN "[GameClient] SETUP_REQ sent!\n");
}

void ClientNetworkHandler::handleSetupAckPacket(const SetupAckPacket *packet) {
    if (gameState.localPlayerId != packet->playerId) {
        printf(
            ANSI_RED
            "[GameClient] Somehow got SETUP_ACK dedicated to another player! This shouldn't happen!\n"
            ANSI_RESET);
    }

    authToken = packet->generatedAuthToken;
    gameState.localPieceType = packet->pieceType;
    //TODO: This technically isn't necessary, but I should at least check if the server is happy with the chosen name
    gameState.localPlayerName = packet->playerName;

    gameState.boardData.boardSize = packet->boardSize;
    gameState.boardData.winConditionLength = packet->winConditionLength;
    gameState.boardData.round = packet->round;

    // playerCount = packet->playerCount;
    gameState.players = {};
    for (const auto player: packet->players) {
        if (player.playerId == 0) {
            continue;
        }
        printf("[%hhu, %s, %hhd, %hhd, %hhd]\n", player.playerId, player.playerName, player.piece,
               player.myTurn, player.isMe);
        gameState.players.push_back(player);

    }

    setupPhase = SetupPhase::CONNECTED;
    this->matchState = NetworkMatchState::IN_GAME_ROOM;

    if (this->screenChangeRequest) {
        this->screenChangeRequest(RequestedScreen::GAME_ROOM);
    }
    printf(ANSI_CYAN "[GameClient] Generated AuthToken: %d Other: [name:%s, id:%hhd]\n" ANSI_RESET,
           authToken, gameState.localPlayerName.c_str(), gameState.localPieceType);
}

void ClientNetworkHandler::handleNewPlayerJoinPacket(const NewPlayerJoinPacket *packet) {
    Player newPlayer{};
    newPlayer.playerId = packet->newPlayerId;
    memset(newPlayer.playerName, 0, MAX_PLAYER_NAME_LENGTH);
    strncpy(newPlayer.playerName, packet->newPlayerName, MAX_PLAYER_NAME_LENGTH - 1);
    newPlayer.piece = packet->newPlayerPieceType;
    newPlayer.isMe = gameState.localPlayerId == packet->newPlayerId;
    newPlayer.myTurn = false;
    newPlayer.wins = 0;
    newPlayer.isHost = packet->isHost;

    // If a player with this id already exists overwrite it
    std::erase_if(
        gameState.players, [packet](const Player &player) { return packet->newPlayerId == player.playerId; });
    gameState.players.push_back(newPlayer);
}

void ClientNetworkHandler::handleSettingsUpdatePacket(const SettingsUpdatePacket *packet) {
    printf(ANSI_GREEN "[GameClient] New Board Size: %hhu, New Win Condition Length: %hhu\n" ANSI_RESET,
           packet->newBoardSize, packet->newWinConditionLength);

    gameState.boardData.boardSize = packet->newBoardSize;
    gameState.boardData.winConditionLength = packet->newWinConditionLength;
}

void ClientNetworkHandler::handlePlayerDisconnectedPacket(const PlayerDisconnectedPacket *packet) {
    printf(ANSI_YELLOW "[GameClient] Player with ID %hhu has disconnected\n" ANSI_RESET, packet->playerId);

    std::erase_if(gameState.players, [packet](const Player &player) {
        return player.playerId == packet->playerId;
    });
}

void ClientNetworkHandler::handleGameStartPacket(const GameStartPacket *packet) {
    printf(ANSI_GREEN "[GameClient] The Game is starting... Started by player with ID %hhu\n" ANSI_RESET,
           packet->requestedByPlayerId);
    this->matchState = NetworkMatchState::ACTIVE_GAME;

    gameState.finishReason = FinishReason::NONE;
    gameState.gameEndPlayer = {};
    gameState.moves.clear();

    BoardData& boardData = gameState.boardData;

    boardData.boardSize = packet->finalBoardSize;
    boardData.winConditionLength = packet->finalWinConditionLength;
    boardData.round = packet->round;
    boardData.turn = packet->turn;
    boardData.actingPlayerId = packet->startingPlayerId;
    for (auto &player: gameState.players) {
        if (player.playerId == packet->startingPlayerId) {
            player.myTurn = true;
        }
    }

    Utils::initializeGameBoard(boardData);
    Utils::deserializeBoard(packet->grid, boardData);

    if (this->screenChangeRequest) {
        this->screenChangeRequest(RequestedScreen::ACTIVE_GAME);
    }
}

bool ClientNetworkHandler::handleBoardStateUpdatePacket(const BoardStateUpdatePacket *packet) {
    if (this->matchState != NetworkMatchState::ACTIVE_GAME) {
        printf(ANSI_RED "[GameClient] Received BOARD_STATE_UPDATE but we aren't in a game!\n" ANSI_RESET);
        return true;
    }

    //update board
    Utils::deserializeBoard(packet->grid, gameState.boardData);

    gameState.boardData.round = packet->round;
    gameState.boardData.turn = packet->turn;
    gameState.boardData.actingPlayerId = packet->actingPlayerId;
    gameState.moves.push_back(packet->lastMove);

    //update players
    gameState.players.clear();
    for (int i = 0; i < packet->playerCount; ++i) {
        gameState.players.push_back(packet->players[i]);
    }
    return false;
}

void ClientNetworkHandler::handleGameEndPacket(const GameEndPacket *packet) {
    printf(ANSI_GREEN "[GameClient] Player with ID %hhu finished the round!\n" ANSI_RESET,
           packet->playerId);

    gameState.finishReason = packet->reason;
    gameState.gameEndPlayer = packet->player;
    std::erase_if(gameState.players, [packet](const Player &player) {
        return player.playerId == packet->playerId;
    });

    if (packet->reason != FinishReason::PLAYER_DISCONNECT) {
        gameState.players.push_back(packet->player);
    }
}
