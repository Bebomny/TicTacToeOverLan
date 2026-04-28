#include "ActiveGameScreen.h"

#include "../BoardRenderer.h"
#include "../DrawUtils.h"
#include "../widgets/ButtonWidget.h"

void ActiveGameScreen::initWidgets() {
    //// Game Widgets ////
    // Play again button
    widgets.insert({
        "play_again",
        ButtonWidget::builder(
            "Play Again",
            [this]() {
                //Send a game start request
                if (onStartGameRequested) {
                    onStartGameRequested(false);
                }
            })
        .setPosition(
            WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f - 350.0f,
            WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y - 70.0f)
        .setSize(300.0f, 50.0f)
        .setTextSize(24)
        .setDisplayCondition([this]() {
            return this->isHost && this->gameState.finishReason != FinishReason::NONE;
        })
        .build()
    });

    // Back to game room button
    widgets.insert({
        "back_to_game_room",
        ButtonWidget::builder(
            "Back to the Game Room",
            [this]() {
                if (onBackToGameRoomRequested) {
                    onBackToGameRoomRequested();
                }
            })
        .setPosition(
            WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f + 50.0f,
            WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y - 70.0f)
        .setSize(300.0f, 50.0f)
        .setTextSize(24)
        .setDisplayCondition([this]() {
            return this->isHost && this->gameState.finishReason != FinishReason::NONE;
        })
        .build()
    });

    //Save replay button
    widgets.insert({
        "save_replay",
        ButtonWidget::builder(
            "Save Replay",
            [this]() {
                if (onSaveReplayRequested) {
                    onSaveReplayRequested();
                }
            })
        .setPosition(
            WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f + 400.0f,
            WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y - 70.0f)
        .setSize(150.0f, 50.0f)
        .setTextSize(24)
        .setDisplayCondition([this]() {
            return this->gameState.finishReason != FinishReason::NONE;
        })
        .build()
    });
}

void ActiveGameScreen::handleInput(const std::optional<sf::Event> &event, const sf::Vector2i &mousePos) {
    Screen::handleInput(event, mousePos);

    if (const auto &btnEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
        if (gameState.isMyTurn() && btnEvent->button == sf::Mouse::Button::Left) {
            const sf::Vector2i gridPos = BoardRenderer::getSquareAt(mousePos, gameState.boardData, BOARD_DRAW_AREA);

            if ((gridPos.x != -1 || gridPos.y != -1) && gameState.finishReason == FinishReason::NONE) {
                printf(ANSI_GREEN "[GameClient] Clicked square at: [%d, %d]\n" ANSI_RESET, gridPos.x, gridPos.y);
                if (onSendMoveRequested) {
                    onSendMoveRequested(gridPos.x, gridPos.y);
                }
            }
        }
    }
}

void ActiveGameScreen::update(sf::Time deltaTime, const sf::Vector2i &mousePos) {
    Screen::update(deltaTime, mousePos);

    this->currentHoveredSquare = BoardRenderer::getSquareAt(mousePos, gameState.boardData, BOARD_DRAW_AREA);
}

void ActiveGameScreen::render(sf::RenderTarget &window) {
    window.clear(sf::Color(BACKGROUND_COLOR));

    BoardRenderer::render(window, gameState.boardData, BOARD_DRAW_AREA, gameState.isMyTurn(),
                          this->currentHoveredSquare);

    sf::Text playingAsText(font);
    playingAsText.setString("You're playing as " + Utils::pieceTypeToString(gameState.localPieceType));
    playingAsText.setCharacterSize(28);
    playingAsText.setFillColor(sf::Color(TEXT_COLOR));
    DrawUtils::centerTextHorizontally(playingAsText);
    playingAsText.setPosition({
        std::floor(WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f),
        std::floor(WIN_TEXT_DRAW_AREA.position.y - WIN_TEXT_DRAW_AREA.size.y / 2.0f)
    });
    window.draw(playingAsText);

    if (gameState.finishReason != FinishReason::NONE) {
        sf::RectangleShape rect(WIN_TEXT_DRAW_AREA.size);
        rect.setPosition(WIN_TEXT_DRAW_AREA.position);
        rect.setFillColor(sf::Color(BACKGROUND_COLOR));
        window.draw(rect);

        sf::Text gameEndText(font);
        gameEndText.setCharacterSize(28);
        gameEndText.setFillColor(sf::Color(TEXT_COLOR));

        switch (gameState.finishReason) {
            default: {
                gameEndText.setString("Game Ended Reason Unknown");
                break;
            }

            case FinishReason::PLAYER_WIN: {
                // Player {} playing {} has won the round!
                std::string winString = "Player[";
                winString.append(std::to_string(gameState.gameEndPlayer.playerId)).append("] ")
                        .append(gameState.gameEndPlayer.playerName)
                        .append(" playing ").append(Utils::pieceTypeToString(gameState.gameEndPlayer.piece))
                        .append(" has won the round!");
                gameEndText.setString(winString);
                break;
            }

            case FinishReason::PLAYER_DISCONNECT: {
                // Player {} has disconnected
                std::string disconnectString = "Player[";
                disconnectString.append(std::to_string(gameState.gameEndPlayer.playerId)).append("] ")
                        .append(gameState.gameEndPlayer.playerName)
                        .append(" playing ").append(Utils::pieceTypeToString(gameState.gameEndPlayer.piece))
                        .append(" has disconnected!");
                gameEndText.setString(disconnectString);
                break;
            }
        }

        DrawUtils::centerText(gameEndText);
        gameEndText.setPosition({
            std::floor(WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f) + 1.0f,
            std::floor(WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y / 7.0f) - 4.0f
        });
        window.draw(gameEndText);

        sf::Text scoreBoardText(font);
        scoreBoardText.setCharacterSize(24);
        scoreBoardText.setFillColor(sf::Color(TEXT_COLOR));
        scoreBoardText.setString("Score Board");
        DrawUtils::centerText(scoreBoardText);
        scoreBoardText.setPosition({
            std::floor(WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f) + 1.0f,
            std::floor(WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y / 7.0f) - 4.0f +
            DEFAULT_WIDGET_Y_OFFSET + 8.0f
        });
        window.draw(scoreBoardText);


        int offset = 1;
        for (const auto &player: gameState.players) {
            sf::Text scoreText(font);
            scoreText.setCharacterSize(DEFAULT_TEXT_SIZE);
            scoreText.setFillColor(sf::Color(TEXT_COLOR));

            std::string pNameString = player.playerName;
            std::string scoreString = pNameString + " " + Utils::pieceTypeToString(player.piece) + " Wins: " +
                                      std::to_string(player.wins);
            scoreText.setString(scoreString);

            DrawUtils::centerText(scoreText);
            scoreText.setPosition({
                std::floor(WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f) + 1.0f,
                std::floor(WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y / 7.0f) - 4.0f +
                DEFAULT_WIDGET_Y_OFFSET + 12.0f + ((DEFAULT_WIDGET_Y_OFFSET - 6.0f) * offset)
            });

            window.draw(scoreText);
            ++offset;
        }


        if (!isHost) {
            sf::Text waitingForHostText(font);
            waitingForHostText.setCharacterSize(24);
            waitingForHostText.setFillColor(sf::Color(TEXT_COLOR));
            waitingForHostText.setString("Waiting for the Host");

            DrawUtils::centerText(waitingForHostText);
            waitingForHostText.setPosition({
                WIN_TEXT_DRAW_AREA.position.x + WIN_TEXT_DRAW_AREA.size.x / 2.0f,
                WIN_TEXT_DRAW_AREA.position.y + WIN_TEXT_DRAW_AREA.size.y - 30.0f
            });
            window.draw(waitingForHostText);
        }
    }

    //Render widgets
    for (const auto &widget: widgets | std::views::values) {
        widget->render(window);
    }
}


