#include "MainMenuScreen.h"

#include <SFML/Graphics/Text.hpp>
#include "../widgets/ButtonWidget.h"
#include "../widgets/TextFieldWidget.h"

void MainMenuScreen::initWidgets() {
    // Player name Text Field
    widgets.insert({
        "player_name_input",
        TextFieldWidget::builder(
            gameState.localPlayerName,
            [this](const std::string &s) { gameState.localPlayerName = s; })
        .setPosition(MAIN_MENU_POSITION.x + 145, MAIN_MENU_POSITION.y + DEFAULT_WIDGET_Y_OFFSET - 1)
        .setMaxChars(20)
        .build()
    });

    // Server IP Text Field
    widgets.insert({
        "server_ip_input",
        TextFieldWidget::builder(
            userInputIP,
            [this](const std::string &s) { this->userInputIP = s; })
        .setPosition(MAIN_MENU_POSITION.x + 170, MAIN_MENU_POSITION.y + (DEFAULT_WIDGET_Y_OFFSET * 2) - 1)
        .setMaxChars(20)
        .build()
    });

    // Host button
    widgets.insert({
            "host",
            ButtonWidget::builder(
                "HOST",
                [this]() {
                    this->isHosting = !this->isHosting;

                    auto *ipWidget = static_cast<TextFieldWidget *>(this->widgets["server_ip_input"].get());

                    if (this->isHosting) {
                        auto parsedOpt = Utils::parseServerAddrAndPort(this->userInputIP);

                        if (parsedOpt.has_value()) {
                            std::string port = parsedOpt.value().second;
                            std::string newLocalText = "localhost:" + port;

                            ipWidget->setText(newLocalText);
                            this->userInputIP = newLocalText;
                        }

                        ipWidget->setActive(false);
                    } else {
                        ipWidget->setActive(true);
                    }

                    if (onHostToggle) {
                        onHostToggle(this->isHosting, userInputIP);
                    }
                })
            .setPosition(MAIN_MENU_POSITION.x, MAIN_MENU_POSITION.y + 4 * DEFAULT_WIDGET_Y_OFFSET + 3)
            .build()
        }
    );

    // Connect button
    widgets.insert({
            "connect",
            ButtonWidget::builder(
                "Connect",
                [this]() {
                    if (onConnectRequested) {
                        onConnectRequested(this->userInputIP);
                    }
                })
            .setPosition(MAIN_MENU_POSITION.x, MAIN_MENU_POSITION.y + 3 * DEFAULT_WIDGET_Y_OFFSET + 1)
            .setSize(100, 24)
            .build()
        }
    );
}

void MainMenuScreen::render(sf::RenderTarget &window) {
    Screen::render(window);

    sf::Text text(this->font);

    text.setString((this->isHosting ? "You are the host!" : "Hello there!"));
    text.setCharacterSize(DEFAULT_TEXT_SIZE);
    text.setFillColor(sf::Color(TEXT_COLOR));
    text.setPosition({MAIN_MENU_POSITION.x, MAIN_MENU_POSITION.y});
    window.draw(text);

    text.setString("Player name:"); // + playerName
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    text.setString("Server Address:"); // + userInputIP
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);
}
