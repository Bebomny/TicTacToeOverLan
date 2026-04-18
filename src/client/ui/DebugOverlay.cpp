#include "DebugOverlay.h"

#include "../../common/DebugUtils.h"
#include "../../common/Utils.h"
#include "SFML/Graphics/Text.hpp"
#include "../ClientGameState.h"
#include "../ClientNetworkHandler.h"
#include "../../server/InternalGameServer.h"

void DebugOverlay::render(sf::RenderTarget &window) const {
    if (!isVisible) {
        return;
    }

    const sf::Vector2u DEBUG_MENU_POSITION{window.getSize().x - 500, 16}; //left corner
    constexpr int TEXT_SIZE = 14;
    constexpr int TEXT_Y_OFFSET{TEXT_SIZE + TEXT_SIZE / 2};

    sf::Text text(font);
    text.setCharacterSize(TEXT_SIZE);
    text.setFillColor(sf::Color(TEXT_COLOR));

    std::string hostString = "Hosting: ";
    hostString += (networkHandler.getIsHost() ? "True" : "False");
    text.setString(hostString);
    text.setPosition({static_cast<float>(DEBUG_MENU_POSITION.x + 20), static_cast<float>(DEBUG_MENU_POSITION.y + 20)});
    window.draw(text);

    text.setString("Server IP: " + networkHandler.getServerAddress() + ":" + networkHandler.getServerPort());
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    text.setString("PlayerID: " + std::to_string(gameState.localPlayerId));
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    text.setString("PlayerName: " + gameState.localPlayerName);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    text.setString("AuthToken: " + std::to_string(networkHandler.getAuthToken()));
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    std::string pieceTypeText = "PieceType: ";
    pieceTypeText += Utils::pieceTypeToString(gameState.localPieceType);
    text.setString(pieceTypeText);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    std::string connectionPhase = "Connection Phase: ";
    connectionPhase += DebugUtils::connectionPhaseToString(networkHandler.getConnectionPhase());
    text.setString(connectionPhase);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    //TODO: Make this prettier -- why are enums like this in cpp???
    std::string setupPhaseString = "Setup Phase: ";
    setupPhaseString += DebugUtils::setupPhaseToString(networkHandler.getSetupPhase());
    text.setString(setupPhaseString);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    std::string finishReasonString = "Finish Reason: ";
    finishReasonString += DebugUtils::finishReasonToString(gameState.finishReason);
    text.setString(finishReasonString);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    std::string playerString = std::format("Players[{}]: [", gameState.players.size());
    for (auto player: gameState.players) {
        std::stringstream ss;
        ss << "{"
                << static_cast<int>(player.playerId) << ", "
                << player.playerName << ", "
                << static_cast<int>(player.piece)
                << ", W" << static_cast<int>(player.wins)
                << (player.isHost ? ", H" : "")
                << "}";

        playerString += ss.str();
    }
    playerString += "]";
    text.setString(playerString);
    text.move({0, TEXT_Y_OFFSET});
    window.draw(text);

    //Internal Server stuff
    if (networkHandler.getIsHost()) {
        text.setString("Internal Game Server Debug");
        text.move({0, TEXT_Y_OFFSET * 2});
        window.draw(text);

        std::string tickString = std::format(
            "Tick: {} Avg: {:.2f}ms Last: {:.2f}ms",
            localServer.getTick(),
            localServer.getAvgTickTime() / 1000000.0,
            localServer.getLastTickTime() / 1000000.0
        );
        text.setString(tickString);
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //server port
        text.setString("ServerPort: " + std::to_string(localServer.getServerPort()));
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //next player id
        text.setString("NextPlayerID: " + std::to_string(localServer.getNextPlayerId()));
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //turn
        text.setString("Turn: " + std::to_string(localServer.getCurrentTurn()));
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //hosting player
        text.setString("HostingPlayerID: " + std::to_string(localServer.getHostingPlayerId()));
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //game settings
        const auto &[srvBoardSize, srvWinConLength] = localServer.getBoardSettings();
        std::string gameSettings =
                "Game Settings[BoardSize: " + std::to_string(srvBoardSize) +
                ", WinConLength: " + std::to_string(srvWinConLength) + "]";
        text.setString(gameSettings);
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //available pieces
        std::string availablePiecesString = "AvPieces[";
        for (const auto &piece: localServer.getAllAvailablePieces()) {
            availablePiecesString += Utils::pieceTypeToString(piece);
            availablePiecesString += ",";
        }
        availablePiecesString += "]";
        text.setString(availablePiecesString);
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //players
        std::string playersString = "Players[";
        for (const auto &player: localServer.getPlayers()) {
            std::stringstream ss;
            ss << "{"
                    << static_cast<int>(player.playerId) << ", "
                    << player.playerName << ", "
                    << static_cast<int>(player.piece) << ", w"
                    << static_cast<int>(player.wins) << ", "
                    << (player.myTurn ? "T" : "F") << "}";
            playersString += ss.str();
        }
        playersString += "]";
        text.setString(playersString);
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);

        //moves
        std::string moveString = "Moves[";
        for (const auto &move: localServer.getMoves()) {
            std::stringstream ss;
            ss << "{"
                    << static_cast<int>(move.playerId)
                    << ", X" << static_cast<int>(move.posX)
                    << ", Y" << static_cast<int>(move.posY)
                    << ", T" << static_cast<int>(move.turnPlaced)
                    << ", " << Utils::pieceTypeToString(move.piece)
                    << "}";
            moveString += ss.str();
        }
        moveString += "]";
        text.setString(moveString);
        text.move({0, TEXT_Y_OFFSET});
        window.draw(text);
    }
}
