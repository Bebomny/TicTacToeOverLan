#ifndef TICTACTOEOVERLAN_REPLAYGAMESCREEN_H
#define TICTACTOEOVERLAN_REPLAYGAMESCREEN_H
#include "../Screen.h"


class ReplayGameScreen : public Screen {
private:
    constexpr static sf::FloatRect BOARD_DRAW_AREA = {
        {436.0f, 60.0f},
        {500.0f, 500.0f}
    };
    constexpr static sf::FloatRect INFO_SECTION_AREA = {
        {36.0f, 60.0f},
        {264.0f, 500.0f}
    };

    sf::Vector2i lastMoveSquare = {-1, -1};

    std::vector<Move> moveHistory;
    size_t currentMoveIndex = 0;

    std::function<void()> onExitReplayRequested;

public:
    ReplayGameScreen(ClientGameState &gameState, const sf::Font &font,
                     const std::vector<Move> &history,
                     const std::function<void()> &exitCb)
        : Screen(gameState, font),
          moveHistory(std::move(history)),
          onExitReplayRequested(exitCb) {
        this->rebuildBoardToCurrentIndex();
    }

private:
    void rebuildBoardToCurrentIndex();

protected:
    void initWidgets() override;

public:
    void render(sf::RenderTarget &window) override;
};


#endif //TICTACTOEOVERLAN_REPLAYGAMESCREEN_H
