#ifndef TICTACTOEOVERLAN_GAMEROOMSCREEN_H
#define TICTACTOEOVERLAN_GAMEROOMSCREEN_H
#include "../Screen.h"
#include "SFML/Graphics/RenderWindow.hpp"


class GameRoomScreen : public Screen {
private:
    constexpr static sf::Vector2f GAME_ROOM_POSITION{36, 36}; //left corner

    bool isHost = false;

    std::function<void(bool)> onStartGameRequested;
    std::function<void()> onDisconnectRequested;
    std::function<void(uint8_t, uint8_t)> onSettingsUpdateRequested;

public:
    GameRoomScreen(ClientGameState &gameState, const sf::Font &font,
                   bool isHost,
                   const std::function<void(bool)> &startGameCb,
                   const std::function<void()> &disconnectCb,
                   const std::function<void(uint8_t, uint8_t)> &settingsCb)
        : Screen(gameState, font),
          isHost(isHost), onStartGameRequested(startGameCb), onDisconnectRequested(disconnectCb),
          onSettingsUpdateRequested(settingsCb) {
    }

protected:
    void initWidgets() override;

public:
    void render(sf::RenderTarget &window) override;
};


#endif //TICTACTOEOVERLAN_GAMEROOMSCREEN_H
