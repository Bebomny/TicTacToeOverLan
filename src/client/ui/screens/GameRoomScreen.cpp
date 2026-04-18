#include "GameRoomScreen.h"

#include "../widgets/ButtonWidget.h"

void GameRoomScreen::initWidgets() {
    //// Game Room Widgets ////
    // Start game button
    widgets.insert({
        "start", ButtonWidget::builder(
            "Start",
            [this]() {
                if (onStartGameRequested) {
                    onStartGameRequested(true);
                }
            })
        .setPosition(GAME_ROOM_POSITION.x, GAME_ROOM_POSITION.y + 5 * DEFAULT_WIDGET_Y_OFFSET - 8.0f)
        .setTextSize(26)
        .setHeight(40)
        .setDisplayCondition([this]() { return this->isHost; })
        .build()
    });

    // Disconnect button
    widgets.insert({
        "disconnect",
        ButtonWidget::builder(
            "Disconnect",
            [this]() {
                if (onDisconnectRequested) {
                    onDisconnectRequested();
                }
            })
        .setPosition(GAME_ROOM_POSITION.x + 141.0f, GAME_ROOM_POSITION.y + 5 * DEFAULT_WIDGET_Y_OFFSET - 8.0f)
        .setTextSize(26)
        .setSize(201, 40)
        .build()
    });

    // +- buttons for boardSize - validated on the server
    widgets.insert({
        "board_size_plus",
        ButtonWidget::builder(
            "+",
            [this]() {
                if (onSettingsUpdateRequested) {
                    onSettingsUpdateRequested(
                        gameState.boardData.boardSize + 1,
                        gameState.boardData.winConditionLength
                    );
                }
            })
        .setPosition(212, GAME_ROOM_POSITION.y + 2 * DEFAULT_WIDGET_Y_OFFSET + 1)
        .setSize(24, 24)
        .setDisplayCondition([this]() { return this->isHost; })
        .build()
    });

    widgets.insert({
        "board_size_minus",
        ButtonWidget::builder(
            "-",
            [this]() {
                if (onSettingsUpdateRequested) {
                    onSettingsUpdateRequested(
                        gameState.boardData.boardSize - 1,
                        gameState.boardData.winConditionLength
                    );
                }
            })
        .setPosition(242, GAME_ROOM_POSITION.y + 2 * DEFAULT_WIDGET_Y_OFFSET + 1)
        .setSize(24, 24)
        .setDisplayCondition([this]() { return this->isHost; })
        .build()
    });

    //+- buttons for win condition length - validated on the server
    widgets.insert({
        "win_condition_plus",
        ButtonWidget::builder(
            "+",
            [this]() {
                if (onSettingsUpdateRequested) {
                    onSettingsUpdateRequested(
                        gameState.boardData.boardSize,
                        gameState.boardData.winConditionLength + 1
                    );
                }
            })
        .setPosition(294, GAME_ROOM_POSITION.y + 3 * DEFAULT_WIDGET_Y_OFFSET + 1)
        .setSize(24, 24)
        .setDisplayCondition([this]() { return this->isHost; })
        .build()
    });

    widgets.insert({
        "win_condition_minus",
        ButtonWidget::builder(
            "-",
            [this]() {
                if (onSettingsUpdateRequested) {
                    onSettingsUpdateRequested(
                        gameState.boardData.boardSize,
                        gameState.boardData.winConditionLength - 1
                    );
                }
            })
        .setPosition(324, GAME_ROOM_POSITION.y + 3 * DEFAULT_WIDGET_Y_OFFSET + 1)
        .setSize(24, 24)
        .setDisplayCondition([this]() { return this->isHost; })
        .build()
    });
}

void GameRoomScreen::render(sf::RenderTarget &window) {
    Screen::render(window);

    sf::Text text(font);

    // Player name
    text.setString("Player name: " + gameState.localPlayerName);
    text.setCharacterSize(DEFAULT_TEXT_SIZE);
    text.setFillColor(sf::Color(TEXT_COLOR));
    text.setPosition({GAME_ROOM_POSITION.x, GAME_ROOM_POSITION.y});
    window.draw(text);

    // Am I the Host
    text.setString((isHost ? "You are the host!" : "Someone else is hosting!"));
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    // Board Size
    text.setString("Board Size: " + std::to_string(gameState.boardData.boardSize));
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    // Win Condition Length
    text.setString("Required in a row: " + std::to_string(gameState.boardData.winConditionLength));
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    // space
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});

    // Start button for the host - initialized in the button widgets
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});

    // space
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});

    // Players
    text.setString("Players[" + std::to_string(gameState.getPlayerCount()) + "]:");
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    for (const auto &player: gameState.players) {
        std::string playerString = "Name: ";
        playerString.append(player.playerName)
                .append("  ID: ").append(std::to_string(player.playerId))
                .append("  Piece: ").append(Utils::pieceTypeToString(player.piece))
                .append(player.isHost ? "  HOST" : "");

        text.setString(playerString);
        text.move({0, DEFAULT_WIDGET_Y_OFFSET});
        window.draw(text);
    }
}
