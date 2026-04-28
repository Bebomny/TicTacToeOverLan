#include "GameClient.h"

#include <thread>

#include "../common/resources/JetBrainsMonoRegularFont.h"
#include "../common/resources/WindowIcon.h"
#include "SFML/Graphics/Image.hpp"
#include "SFML/Graphics/Text.hpp"
#include "ui/BoardRenderer.h"
#include "ui/screens/ActiveGameScreen.h"
#include "ui/screens/GameRoomScreen.h"
#include "ui/screens/MainMenuScreen.h"
#include "ui/screens/ReplayGameScreen.h"
#include "ui/widgets/ButtonWidget.h"
#include "ui/widgets/TextFieldWidget.h"

GameClient::GameClient() : networkHandler(gameState),
                           debugOverlay(font, gameState, networkHandler, localServer) {
    //Initialize the board with default settings
    Utils::initializeGameBoard(gameState.boardData);

    window.create(sf::VideoMode({1500, 600}), "TicTacToe Ultimate Editionn", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    clock.start();

    sf::Image icon;
    if (!icon.loadFromMemory(TicTacToeOverLan_ICON_DATA, sizeof(TicTacToeOverLan_ICON_DATA))) {
        printf(ANSI_RED "[GameClient] Failed to load the embedded icon\n" ANSI_RESET);
        return;
    }
    window.setIcon(icon);

    if (!font.openFromMemory(JetBrainsMono_Regular, JetBrainsMono_Regular_Len)) {
        printf(ANSI_RED "[GameClient] Failed to load the embedded font\n" ANSI_RESET);
        return;
    }

    ButtonBuilder::initFont(font);
    TextFieldBuilder::initFont(font);

    networkHandler.setOnRequestScreenChange([this](RequestedScreen screen) {
        if (screen == RequestedScreen::ACTIVE_GAME) {
            this->loadActiveGameScreen();
        } else if (screen == RequestedScreen::GAME_ROOM) {
            this->loadGameRoomScreen();
        } else if (screen == RequestedScreen::MAIN_MENU) {
            this->loadMainMenuScreen();
        }
    });

    this->loadMainMenuScreen();

    printf(ANSI_GREEN "[GameClient] Setup finished!\n" ANSI_RESET);
}

void GameClient::run() {
    while (window.isOpen()) {
        if (this->pendingScreen) {
            currentScreen = std::move(pendingScreen);
            currentScreen->init();
        }

        this->handleInput();
        this->update();
        this->render();
    }
}

void GameClient::handleInput() {
    const sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        //Absolute key events, handled in any client state
        if (const auto keyEvent = event->getIf<sf::Event::KeyPressed>()) {
            if (keyEvent->code == sf::Keyboard::Key::F3) {
                debugOverlay.toggleVisibility();
            }
        }

        currentScreen->handleInput(event, mousePos);
    }
}

void GameClient::update() {
    const sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    const sf::Time deltaTime = clock.restart();

    networkHandler.update();
    currentScreen->update(deltaTime, mousePos);
}

void GameClient::render() {
    currentScreen->render(window);

    debugOverlay.render(window);

    window.display();
}

void GameClient::startInternalServerThread(int port) {
    printf(ANSI_CYAN "[GameClient] Internal Server is starting...\n" ANSI_RESET);
    serverThread = std::thread([this, port]() {
        localServer.start(port);
    });
}

void GameClient::stopInternalServerThread() {
    if (localServer.getTick() > 0 || serverThread.joinable()) {
        printf(ANSI_YELLOW "[GameClient] Internal Server is stopping...\n" ANSI_RESET);
        localServer.stop();

        if (serverThread.joinable()) {
            serverThread.join();
        }
    }
}

void GameClient::handleConnectRequest(const std::string &rawInputIP) {
    auto parsedOpt = Utils::parseServerAddrAndPort(rawInputIP);

    if (parsedOpt.has_value()) {
        std::string ip = parsedOpt.value().first;
        std::string port = parsedOpt.value().second;

        this->networkHandler.connectAndSetup(ip, port);
    } else {
        // TODO: error handling here
    }
}

void GameClient::handleHostToggleRequest(bool startHosting, const std::string &rawInputIP) {
    if (startHosting) {
        auto parsedOpt = Utils::parseServerAddrAndPort(rawInputIP);
        if (!parsedOpt.has_value()) {
            printf(ANSI_RED "[GameClient] Invalid address and port, can't start the server with this!\n" ANSI_RESET);
            return;
        }

        std::string port = parsedOpt.value().second;

        this->startInternalServerThread(std::stoi(port));

        this->networkHandler.setHostState(true);
        this->networkHandler.connectAndSetup("127.0.0.1", port);
    } else {
        this->networkHandler.setHostState(false);
        this->networkHandler.disconnect();
        this->stopInternalServerThread();
    }
}

void GameClient::loadMainMenuScreen() {
    auto connectCb = [this](const std::string &ip) {
        this->handleConnectRequest(ip);
    };

    auto hostCb = [this](bool startHosting, const std::string &rawInputIP) {
        this->handleHostToggleRequest(startHosting, rawInputIP);
    };

    auto playCb = [this](const std::string &filename) {
        this->loadReplayGameScreen(filename);
    };

    this->setScreen(std::make_unique<MainMenuScreen>(
        gameState,
        font,
        connectCb,
        hostCb,
        playCb
    ));
}

void GameClient::loadGameRoomScreen() {
    auto startCb = [this](bool newGame) {
        this->networkHandler.startGame(newGame);
    };

    auto disconnectCb = [this]() {
        this->networkHandler.disconnect();
    };

    auto settingsCb = [this](uint8_t size, uint8_t winCondition) {
        this->networkHandler.requestBoardSettingsUpdate(size, winCondition);
    };

    this->setScreen(std::make_unique<GameRoomScreen>(
        gameState,
        font,
        networkHandler.getIsHost(),
        startCb,
        disconnectCb,
        settingsCb
    ));
}

void GameClient::loadActiveGameScreen() {
    auto startCb = [this](bool newGame) {
        this->networkHandler.startGame(newGame);
    };

    auto backToGameRoomCb = [this]() {
        this->networkHandler.sendBackToGameRoomRequest();
    };

    auto sendMoveCb = [this](uint8_t x, uint8_t y) {
        this->networkHandler.sendMove(x, y);
    };

    auto saveReplayCb = [this]() {
        const std::string filename = "replays/replay_" + std::to_string(std::time(nullptr)) + ".replay";

        std::printf(ANSI_CYAN "[GameClient] Saving replay to: %s\n" ANSI_RESET, filename.c_str());

        //These files are very small so we wont be launching a separate thread for it,
        // but it could easily be done with std::async
        ReplayManager::saveReplay(
            filename,
            this->gameState.boardData,
            this->gameState.players,
            this->gameState.moves);

        std::printf(ANSI_GREEN "[GameClient] Replay saved successfully\n" ANSI_RESET);
    };

    this->setScreen(std::make_unique<ActiveGameScreen>(
        gameState,
        font,
        networkHandler.getIsHost(),
        startCb,
        backToGameRoomCb,
        sendMoveCb,
        saveReplayCb
    ));
}

void GameClient::loadReplayGameScreen(const std::string &filename) {
    std::printf(ANSI_CYAN "[GameClient] Loading replay %s\n" ANSI_RESET, filename.c_str());
    BoardData loadedBoard;
    std::vector<Player> loadedPlayers;
    std::vector<Move> loadedHistory;

    if (!ReplayManager::loadReplay(filename, loadedBoard, loadedPlayers, loadedHistory)) {
        printf(ANSI_RED "[GameClient] Failed to load replay: %s\n" ANSI_RESET, filename.c_str());
        return;
    }

    this->gameState.boardData = loadedBoard;
    this->gameState.players = loadedPlayers;
    this->gameState.moves = loadedHistory;
    this->gameState.finishReason = FinishReason::NONE;

    auto exitCb = [this]() {
        this->loadMainMenuScreen();
    };

    std::printf(ANSI_GREEN "[GameClient] Playing replay: %s\n" ANSI_RESET, filename.c_str());
    this->setScreen(std::make_unique<ReplayGameScreen>(
        this->gameState,
        this->font,
        loadedHistory,
        exitCb
    ));
}

GameClient::~GameClient() {
    networkHandler.disconnect();
    this->stopInternalServerThread();
}



