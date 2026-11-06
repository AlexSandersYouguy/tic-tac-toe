#pragma once

#include "core/game.hpp"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>

namespace ttt::ui {

class BoardView {
  public:
    static constexpr float width = 800.f;
    static constexpr float height = 900.f;

    // Coordinates are in the logical view, after the window's resize transform.
    [[nodiscard]] static std::optional<Position> cell_at(sf::Vector2f point) noexcept;
    void draw(sf::RenderTarget &target, const sf::Font &font, const Game &game, std::optional<Position> hovered) const;
};

} // namespace ttt::ui
