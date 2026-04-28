#ifndef TICTACTOEOVERLAN_ACTIVEGAMESCREEN_H
#define TICTACTOEOVERLAN_ACTIVEGAMESCREEN_H
#include "../Screen.h"
#include "SFML/Graphics/RenderWindow.hpp"


class ActiveGameScreen : public Screen {
private:
    constexpr static sf::FloatRect BOARD_DRAW_AREA = {
        {300.0f, 60.0f},
        {500.0f, 500.0f}
    };
    constexpr static sf::FloatRect WIN_TEXT_DRAW_AREA = {
        {
            BOARD_DRAW_AREA.position.x - 50.0f,
            BOARD_DRAW_AREA.position.y + (BOARD_DRAW_AREA.size.y / 2.0f) - 150.0f
        },
        {600.0f, 300.0f}
    };

    bool isHost = false;
    sf::Vector2i currentHoveredSquare = {-1, -1};

    std::function<void(bool)> onStartGameRequested;
    std::function<void()> onBackToGameRoomRequested;
    std::function<void(uint8_t, uint8_t)> onSendMoveRequested;
    std::function<void()> onSaveReplayRequested;

public:
    ActiveGameScreen(ClientGameState &gameState, const sf::Font &font,
                     bool isHost,
                     const std::function<void(bool)> &startGameCb,
                     const std::function<void()> &backToGameRoomCb,
                     const std::function<void(uint8_t, uint8_t)> &sendMoveCb,
                     const std::function<void()> &saveReplayCb)
        : Screen(gameState, font), isHost(isHost), onStartGameRequested(startGameCb),
          onBackToGameRoomRequested(backToGameRoomCb), onSendMoveRequested(sendMoveCb),
          onSaveReplayRequested(saveReplayCb) {
    }

protected:
    void initWidgets() override;

public:
    void handleInput(const std::optional<sf::Event> &event, const sf::Vector2i &mousePos) override;

    void update(sf::Time deltaTime, const sf::Vector2i &mousePos) override;

    void render(sf::RenderTarget &window) override;
};


#endif //TICTACTOEOVERLAN_ACTIVEGAMESCREEN_H
