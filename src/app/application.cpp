#include "application.hpp"
#include "font_data.hpp"

#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <algorithm>
#include <stdexcept>

namespace ttt::app {

Application::Application() {
    if (!font_.loadFromMemory(resources::font_data, sizeof(resources::font_data))) {
        throw std::runtime_error("Could not load the embedded Poppins font");
    }
    // Fit smaller desktops while retaining the same logical coordinates.
    const auto desktop = sf::VideoMode::getDesktopMode();
    const float scale = std::min({1.f, static_cast<float>(desktop.width) * 0.9f / ui::BoardView::width,
                                  static_cast<float>(desktop.height) * 0.85f / ui::BoardView::height});
    const auto window_height = static_cast<unsigned int>(ui::BoardView::height * scale);
    const auto window_width = static_cast<unsigned int>(ui::BoardView::width * scale);
    window_.create(sf::VideoMode(window_width, window_height), "Tic Tac Toe");
    window_.setFramerateLimit(60);
    window_.setKeyRepeatEnabled(false);
    resize(window_width, window_height);
}

int Application::run() {
    while (window_.isOpen()) {
        sf::Event event{};
        while (window_.pollEvent(event)) {
            handle_event(event);
        }
        if (!window_.isOpen()) {
            break;
        }
        const auto hovered = window_.hasFocus()
                                 ? ui::BoardView::cell_at(window_.mapPixelToCoords(sf::Mouse::getPosition(window_)))
                                 : std::nullopt;
        window_.clear(sf::Color{33, 48, 53});
        board_view_.draw(window_, font_, game_, hovered);
        window_.display();
    }
    return 0;
}

void Application::handle_event(const sf::Event &event) {
    switch (event.type) {
    case sf::Event::Closed:
        window_.close();
        break;
    case sf::Event::Resized:
        resize(event.size.width, event.size.height);
        break;
    case sf::Event::KeyPressed:
        if (event.key.code == sf::Keyboard::Escape) {
            window_.close();
        } else if (event.key.code == sf::Keyboard::R || event.key.code == sf::Keyboard::BackSpace) {
            game_.reset();
        }
        break;
    case sf::Event::MouseButtonPressed:
        if (event.mouseButton.button == sf::Mouse::Left) {
            const auto cell =
                ui::BoardView::cell_at(window_.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y}));
            if (cell) {
                (void)game_.play(*cell);
            }
        }
        break;
    default:
        break;
    }
}

void Application::resize(unsigned int width, unsigned int height) {
    if (width == 0 || height == 0) {
        return;
    }
    sf::View view(sf::FloatRect{0.f, 0.f, ui::BoardView::width, ui::BoardView::height});
    const float window_ratio = static_cast<float>(width) / static_cast<float>(height);
    constexpr float view_ratio = ui::BoardView::width / ui::BoardView::height;
    sf::FloatRect viewport{0.f, 0.f, 1.f, 1.f};
    if (window_ratio > view_ratio) {
        viewport.width = view_ratio / window_ratio;
        viewport.left = (1.f - viewport.width) / 2.f;
    } else {
        viewport.height = window_ratio / view_ratio;
        viewport.top = (1.f - viewport.height) / 2.f;
    }
    view.setViewport(viewport);
    window_.setView(view);
}

} // namespace ttt::app
