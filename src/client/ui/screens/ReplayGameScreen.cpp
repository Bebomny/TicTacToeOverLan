#include "ReplayGameScreen.h"

#include "../BoardRenderer.h"
#include "../DrawUtils.h"
#include "../widgets/ButtonWidget.h"

void ReplayGameScreen::rebuildBoardToCurrentIndex() {
    Utils::initializeGameBoard(gameState.boardData);

    // const Move& lastMove = moveHistory[currentMoveIndex];
    // lastMoveSquare = {lastMove.posX, lastMove.posY};
    if (currentMoveIndex > 0) {
        const Move& lastMove = moveHistory[currentMoveIndex - 1];
        lastMoveSquare = {lastMove.posX, lastMove.posY};
    } else {
        lastMoveSquare = {-1, -1};
    }

    for (size_t i = 0; i < currentMoveIndex; ++i) {
        const Move &move = moveHistory[i];
        BoardSquare square{};
        square.piece = move.piece;
        square.playerId = move.playerId;
        square.turnPlaced = move.turnPlaced;

        gameState.boardData.setSquareAt(move.posX, move.posY, square);
    }
}

void ReplayGameScreen::initWidgets() {
    widgets.insert({
        "exit_replay",
        ButtonWidget::builder(
            "Exit Replay",
            [this]() {
                if (onExitReplayRequested) {
                    onExitReplayRequested();
                }
            })
        .setPosition(INFO_SECTION_AREA.position.x, INFO_SECTION_AREA.position.y)
        .setSize(150.0f, 36.0f)
        .build()
    });

    widgets.insert({
        "prev_move",
        ButtonWidget::builder(
            "< Prev",
            [this]() {
                if (this->currentMoveIndex > 0) {
                    this->currentMoveIndex--;
                    this->rebuildBoardToCurrentIndex();
                }
            })
        .setPosition(INFO_SECTION_AREA.position.x, INFO_SECTION_AREA.position.y + 44.0f)
        .setSize(80.0f, 40.0f)
        .build()
    });

    widgets.insert({
        "next_move",
        ButtonWidget::builder(
            "Next >",
            [this]() {
                if (this->currentMoveIndex < this->moveHistory.size()) {
                    this->currentMoveIndex++;
                    this->rebuildBoardToCurrentIndex();
                }
            })
        .setPosition(INFO_SECTION_AREA.position.x + INFO_SECTION_AREA.size.x - 80.0f, INFO_SECTION_AREA.position.y + 44.0f)
        .setSize(80.0f, 40.0f)
        .build()
    });
}

void ReplayGameScreen::render(sf::RenderTarget &window) {
    Screen::render(window);

    BoardRenderer::render(window, gameState.boardData, BOARD_DRAW_AREA, false, this->lastMoveSquare);

    sf::Text headerText(font);
    headerText.setString("Replay Mode");
    headerText.setCharacterSize(28);
    headerText.setFillColor(sf::Color(TEXT_COLOR));
    DrawUtils::centerTextHorizontally(headerText);
    headerText.setPosition({
        std::floor(BOARD_DRAW_AREA.position.x + BOARD_DRAW_AREA.size.x / 2.0f),
        std::floor(BOARD_DRAW_AREA.position.y - 30.0f)
    });
    window.draw(headerText);

    sf::Text timelineText(font);
    timelineText.setString("Move: " + std::to_string(currentMoveIndex) + " / " + std::to_string(moveHistory.size()));
    timelineText.setCharacterSize(24);
    timelineText.setFillColor(sf::Color(TEXT_COLOR));
    DrawUtils::centerTextHorizontally(timelineText);
    timelineText.setPosition({
        std::floor(INFO_SECTION_AREA.position.x + INFO_SECTION_AREA.size.x / 2.0f),
        std::floor(INFO_SECTION_AREA.position.y + 100.0f)
    });
    window.draw(timelineText);

    sf::Text playedByText(font);
    playedByText.setString("Played by");
    playedByText.setCharacterSize(20);
    playedByText.setFillColor(sf::Color(TEXT_COLOR));
    playedByText.setPosition({
        std::floor(INFO_SECTION_AREA.position.x),
        std::floor(INFO_SECTION_AREA.position.y + 100.0f + DEFAULT_WIDGET_Y_OFFSET)
    });
    window.draw(playedByText);

    int yOffset = 2;
    for (const Player& player : gameState.players) {
        sf::Text playerText(font);
        playerText.setString(player.playerName);
        playerText.setCharacterSize(18);
        playerText.setFillColor(sf::Color(TEXT_COLOR));
        playerText.setPosition({
            std::floor(INFO_SECTION_AREA.position.x),
            std::floor(INFO_SECTION_AREA.position.y + 100.0f + yOffset * DEFAULT_WIDGET_Y_OFFSET)
        });
        window.draw(playerText);

        playerText.setString(Utils::pieceTypeToString(player.piece));
        playerText.move({120.0f, 0.0f});
        window.draw(playerText);

        if (player.playerId == moveHistory.back().playerId) {
            playerText.setString("Winner");
            playerText.move({120.0f, 0.0f});
            window.draw(playerText);
        }

        yOffset += 1;
    }
}
