#pragma once

#include "core/game.hpp"
#include "ui/board_view.hpp"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

namespace ttt::app {

// Translates OS events into model actions and manages the window lifetime.
class Application {
  public:
    Application();
    int run();

  private:
    void handle_event(const sf::Event &event);
    void resize(unsigned int width, unsigned int height);

    Game game_;
    sf::Font font_;
    sf::RenderWindow window_;
    ui::BoardView board_view_;
};

} // namespace ttt::app
