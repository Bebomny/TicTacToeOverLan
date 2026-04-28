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
    std::unique_ptr<Screen> pendingScreen;

    void setScreen(std::unique_ptr<Screen> newScreen) {
        this->pendingScreen = std::move(newScreen);
    }

    //Server Connection
    InternalGameServer localServer; // The logic object
    std::thread serverThread; // The handle to the execution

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

    /**
     * @brief Loads all callbacks required for the Active Game Screen to be created, and sets the current screen to it
     */
    void loadReplayGameScreen(const std::string& filename);
};


#endif //TICTACTOEOVERLAN_GAMECLIENT_H
