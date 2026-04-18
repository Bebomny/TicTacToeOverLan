#ifndef TICTACTOEOVERLAN_DEBUGOVERLAY_H
#define TICTACTOEOVERLAN_DEBUGOVERLAY_H
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderTarget.hpp"

class InternalGameServer;
class ClientNetworkHandler;
struct ClientGameState;

/**
 * @brief Overlays debug information (FPS, network stats, etc.) in a separate menu.
 */
class DebugOverlay {
private:
    sf::Font& font;
    ClientGameState& gameState;
    ClientNetworkHandler& networkHandler;
    InternalGameServer& localServer;

    bool isVisible = false;

public:
    DebugOverlay(sf::Font &font, ClientGameState &game_state, ClientNetworkHandler &network_handler,
        InternalGameServer &local_server)
        : font(font),
          gameState(game_state),
          networkHandler(network_handler),
          localServer(local_server) {
    }

    void toggleVisibility() {
        isVisible = !isVisible;
    }

    void render(sf::RenderTarget& window) const;
};


#endif //TICTACTOEOVERLAN_DEBUGOVERLAY_H