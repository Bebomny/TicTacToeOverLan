#ifndef TICTACTOEOVERLAN_SCREEN_H
#define TICTACTOEOVERLAN_SCREEN_H
#include <map>
#include <ranges>
#include <memory>

#include "../ClientGameState.h"
#include "widgets/Widget.h"
#include "../../common/Utils.h"

class Screen {
protected:
    constexpr static int DEFAULT_TEXT_SIZE = 20;
    constexpr static int DEFAULT_WIDGET_Y_OFFSET{DEFAULT_TEXT_SIZE + DEFAULT_TEXT_SIZE / 2};

    ClientGameState& gameState;
    sf::Font font;
    std::map<std::string, std::unique_ptr<Widget>> widgets;

    virtual void initWidgets() = 0;

    Screen(ClientGameState& gameState, const sf::Font &font) : gameState(gameState), font(font) {}


public:
    virtual ~Screen() = default;

    virtual void init() {
        this->initWidgets();
    };

    virtual void handleInput(const std::optional<sf::Event>& event, const sf::Vector2i& mousePos) {
        // Handle widgets
        // TODO: [idea] Maybe iterate backwards to let top buttons capture events first?
        for (const auto &widget: widgets | std::views::values) {
            if (widget->handleEvent(event, mousePos)) {
                // The event got consumed, so we can stop processing it and go to the next
                // this breaks focus functionality in TextFieldWidget, so disabled for now.
                //break;
            }
        }
    };

    virtual void update(sf::Time deltaTime, const sf::Vector2i& mousePos) {
        //Update widgets
        for (const auto &widget: widgets | std::views::values) {
            widget->update(deltaTime, mousePos);
        }
    };

    virtual void render(sf::RenderTarget &window) {
        window.clear(sf::Color(BACKGROUND_COLOR));

        //Render widgets
        for (const auto &widget: widgets | std::views::values) {
            widget->render(window);
        }
    };
};

#endif //TICTACTOEOVERLAN_SCREEN_H