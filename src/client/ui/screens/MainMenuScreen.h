#ifndef TICTACTOEOVERLAN_MAINMENUSCREEN_H
#define TICTACTOEOVERLAN_MAINMENUSCREEN_H
#include "../Screen.h"
#include "SFML/Graphics/RenderWindow.hpp"


class MainMenuScreen : public Screen {
private:
    constexpr static sf::Vector2f MAIN_MENU_POSITION{36, 36}; //left corner

    std::string userInputIP = "localhost:27015";
    std::function<void(const std::string &)> onConnectRequested;

    bool isHosting = false;
    std::function<void(bool, const std::string &)> onHostToggle;

protected:
    void initWidgets() override;

public:
    MainMenuScreen(ClientGameState &gameState, const sf::Font &font,
                   const std::function<void(const std::string &)> &connectCallback,
                   const std::function<void(bool, const std::string &rawInputIP)> &onHostToggleCallback)
        : Screen(gameState, font), onConnectRequested(connectCallback), onHostToggle(onHostToggleCallback) {
    }

    void render(sf::RenderTarget &window) override;
};


#endif //TICTACTOEOVERLAN_MAINMENUSCREEN_H
