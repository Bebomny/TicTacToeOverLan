#ifndef TICTACTOEOVERLAN_GAMECLIENT_H
#define TICTACTOEOVERLAN_GAMECLIENT_H
#include <regex>
#include <thread>

#include "ClientGameState.h"
#include "ClientNetworkHandler.h"
#include "../server/InternalGameServer.h"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "ui/DebugOverlay.h"
#include "ui/Screen.h"

/**
 * @brief The main application controller.
 * <br> This class manages the entire lifecycle of the client application,
 * including the main game loop (Input -> Update -> Render), window management,
 * networking (client and internal host), and the UI widget registry.
 */
class GameClient {
public:
    sf::RenderWindow window;
    sf::Clock clock;
    sf::Font font;

    ClientGameState gameState;
    ClientNetworkHandler networkHandler;
    DebugOverlay debugOverlay;

    //Inbuilt screen manager(for now)
    std::unique_ptr<Screen> currentScreen;

    void setScreen(std::unique_ptr<Screen> newScreen) {
        currentScreen = std::move(newScreen);
        currentScreen->init();
    }

    //Server Connection
    InternalGameServer localServer; // The logic object
    std::thread serverThread; // The handle to the execution

    //PRE refactor
    // GamePhase gamePhase = GamePhase::UNKNOWN;

    // NetworkManager networkManager;

    //Menus and windows
    // ClientState clientState;
    // std::map<std::string, std::unique_ptr<Widget> > widgets;
    // bool debugEnabled = false;


    // std::string serverAddress;
    // std::string serverPort;
    // bool hosting = false;

    //The player
    // uint8_t playerId;
    // std::string playerName;
    // int32_t initialToken;
    // int32_t authToken;
    // PieceType pieceType;

    //The board
    // BoardData boardData{};
    // uint8_t playerCount;
    // std::vector<Player> players;
    // std::vector<Move> moves;
    // Move lastMove;
    // bool isMyTurn = false;
    // FinishReason finishReason;
    // Player gameEndPlayer;

    GameClient();

    ~GameClient();

    /**
     * @brief Main Application Loop.
     * <br> Contains the `while(window.isOpen())` loop.
     * <br> Sequentially calls `handleInput()`, `update()`, and `render()`.
     */
    void run();

private:
    /**
     * @brief Polls SFML events and delegates them to specific state handlers.
     */
    void handleInput();

    /**
     * @brief Processes game logic (network packets, state transitions).
     */
    void update();

    /**
     * @brief Clears the window and calls the appropriate render method for the current ClientState.
     */
    void render();

    /**
     * @brief Spins up the internal server instance in a separate thread.
     * <br> Called when the user chooses "Host Game".
     */
    void startInternalServerThread(int port);

    /**
     * @brief Signals the internal server to stop.
     */
    void stopInternalServerThread();

    //Action callbacks
    void handleConnectRequest(const std::string &rawInputIP);

    void handleHostToggleRequest(bool startHosting, const std::string &rawInputIP);

    //Screen loaders
    /**
     * @brief Loads all callbacks required for the Main Menu Screen to be created, and sets the current screen to it
     */
    void loadMainMenuScreen();

    /**
     * @brief Loads all callbacks required for the Game Room Screen to be created, and sets the current screen to it
     */
    void loadGameRoomScreen();

    /**
     * @brief Loads all callbacks required for the Active Game Screen to be created, and sets the current screen to it
     */
    void loadActiveGameScreen();
};


#endif //TICTACTOEOVERLAN_GAMECLIENT_H
