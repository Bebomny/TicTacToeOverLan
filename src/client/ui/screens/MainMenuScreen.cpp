#include "MainMenuScreen.h"

#include <SFML/Graphics/Text.hpp>
#include "../widgets/ButtonWidget.h"
#include "../widgets/TextFieldWidget.h"

void MainMenuScreen::initWidgets() {
    //Lazy loading here maybe? to little impact for it to matter
    ReplayManager::findReplays("replays/", this->localReplayList);

    // Player name Text Field
    widgets.insert({
        "player_name_input",
        TextFieldWidget::builder(
            gameState.localPlayerName,
            [this](const std::string &s) { gameState.localPlayerName = s; })
        .setPosition(MAIN_MENU_POSITION.x + 150, MAIN_MENU_POSITION.y + DEFAULT_WIDGET_Y_OFFSET - 1)
        .setMaxChars(20)
        .build()
    });

    // Server IP Text Field
    widgets.insert({
        "server_ip_input",
        TextFieldWidget::builder(
            userInputIP,
            [this](const std::string &s) { this->userInputIP = s; })
        .setPosition(MAIN_MENU_POSITION.x + 180, MAIN_MENU_POSITION.y + (DEFAULT_WIDGET_Y_OFFSET * 2) - 1)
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

                    auto *ipWidget = dynamic_cast<TextFieldWidget *>(this->widgets["server_ip_input"].get());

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

    // Replay buttons
    int yOffset = 1;
    for (const auto &entry: this->localReplayList) {
        widgets.insert({
            "replay_" + entry.filename,
            ButtonWidget::builder(
                entry.filename + " | Moves: " + std::to_string(entry.moveCount),
                [this, entry]() {
                    if (onPlayReplayRequested) {
                        onPlayReplayRequested(entry.filename);
                    }
                })
            .setPosition(REPLAY_MENU_POSITION.x, REPLAY_MENU_POSITION.y + yOffset * DEFAULT_WIDGET_Y_OFFSET)
            .setSize(600, 28)
            .build()
        });
        yOffset++;
    }
}

void MainMenuScreen::render(sf::RenderTarget &window) {
    Screen::render(window);

    sf::Text text(this->font);

    //Main options
    text.setString((this->isHosting ? "You are the host!" : "Hello there!"));
    text.setCharacterSize(DEFAULT_TEXT_SIZE);
    text.setFillColor(sf::Color(TEXT_COLOR));
    text.setPosition({MAIN_MENU_POSITION.x, MAIN_MENU_POSITION.y});
    window.draw(text);

    text.setString("Player Name:"); // + playerName
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    text.setString("Server Address:"); // + userInputIP
    text.move({0, DEFAULT_WIDGET_Y_OFFSET});
    window.draw(text);

    //Replay section
    text.setString("Replays");
    text.setPosition({REPLAY_MENU_POSITION.x, REPLAY_MENU_POSITION.y});
    window.draw(text);

    if (this->localReplayList.empty()) {
        text.setString("No replays found");
        text.move({0, DEFAULT_WIDGET_Y_OFFSET});
        window.draw(text);
    }
}
