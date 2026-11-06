#include "board_view.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <cmath>
#include <string>

namespace ttt::ui {
namespace {

constexpr float board_left = 100.f;
constexpr float board_top = 190.f;
constexpr float cell_size = 200.f;
constexpr float gap = 8.f;
const sf::Color background{50, 168, 145};
const sf::Color ink{42, 65, 70};
const sf::Color paper{232, 242, 237};

sf::Vector2f cell_center(Position cell) {
    return {board_left + (static_cast<float>(cell.column) + 0.5f) * cell_size,
            board_top + (static_cast<float>(cell.row) + 0.5f) * cell_size};
}

void text(sf::RenderTarget &target, const sf::Font &font, const std::string &label, unsigned int size, float y,
          sf::Color color) {
    sf::Text drawable(label, font, size);
    const auto bounds = drawable.getLocalBounds();
    drawable.setOrigin(bounds.left + bounds.width / 2.f, bounds.top);
    drawable.setPosition(BoardView::width / 2.f, y);
    drawable.setFillColor(color);
    target.draw(drawable);
}

void stroke(sf::RenderTarget &target, sf::Vector2f from, sf::Vector2f to, float thickness, sf::Color color) {
    const auto delta = to - from;
    sf::RectangleShape line({std::sqrt(delta.x * delta.x + delta.y * delta.y), thickness});
    line.setOrigin(0.f, thickness / 2.f);
    line.setPosition(from);
    line.setRotation(std::atan2(delta.y, delta.x) * 180.f / 3.14159265f);
    line.setFillColor(color);
    target.draw(line);
}

void mark(sf::RenderTarget &target, Mark value, sf::Vector2f center) {
    constexpr float radius = 55.f;
    if (value == Mark::Cross) {
        stroke(target, center + sf::Vector2f{-radius, -radius}, center + sf::Vector2f{radius, radius}, 14.f, ink);
        stroke(target, center + sf::Vector2f{radius, -radius}, center + sf::Vector2f{-radius, radius}, 14.f, ink);
    } else if (value == Mark::Nought) {
        sf::CircleShape ring(radius, 96);
        ring.setOrigin(radius, radius);
        ring.setPosition(center);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(12.f);
        ring.setOutlineColor(paper);
        target.draw(ring);
    }
}

std::string status(const Game &game) {
    switch (game.outcome()) {
    case Outcome::CrossWins:
        return "X wins!";
    case Outcome::NoughtWins:
        return "O wins!";
    case Outcome::Draw:
        return "It's a draw";
    case Outcome::InProgress:
        return game.current_player() == Mark::Cross ? "X's turn" : "O's turn";
    }
    return {};
}

} // namespace

std::optional<Position> BoardView::cell_at(sf::Vector2f point) noexcept {
    // Positive comparisons also reject NaNs before converting to integers.
    const float x = point.x - board_left;
    const float y = point.y - board_top;
    constexpr float board_size = cell_size * static_cast<float>(Game::board_size);
    if (!(x >= 0.f && y >= 0.f && x < board_size && y < board_size)) {
        return std::nullopt;
    }
    const auto column = static_cast<std::size_t>(x / cell_size);
    const auto row = static_cast<std::size_t>(y / cell_size);
    const float local_x = x - static_cast<float>(column) * cell_size;
    const float local_y = y - static_cast<float>(row) * cell_size;
    if (local_x < gap / 2.f || local_x >= cell_size - gap / 2.f || local_y < gap / 2.f ||
        local_y >= cell_size - gap / 2.f) {
        return std::nullopt;
    }
    return Position{row, column};
}

void BoardView::draw(sf::RenderTarget &target, const sf::Font &font, const Game &game,
                     std::optional<Position> hovered) const {
    sf::RectangleShape canvas({width, height});
    canvas.setFillColor(background);
    target.draw(canvas);
    text(target, font, "TIC TAC TOE", 44, 42.f, ink);
    text(target, font, status(game), 30, 112.f, paper);

    sf::RectangleShape grid({cell_size * 3.f, cell_size * 3.f});
    grid.setPosition(board_left, board_top);
    grid.setFillColor(ink);
    target.draw(grid);

    for (std::size_t row = 0; row < Game::board_size; ++row) {
        for (std::size_t column = 0; column < Game::board_size; ++column) {
            const Position position{row, column};
            const auto center = cell_center(position);
            sf::RectangleShape tile({cell_size - gap, cell_size - gap});
            tile.setOrigin((cell_size - gap) / 2.f, (cell_size - gap) / 2.f);
            tile.setPosition(center);
            const bool highlight = hovered && hovered->row == row && hovered->column == column &&
                                   game.outcome() == Outcome::InProgress && game.at(position) == Mark::Empty;
            tile.setFillColor(highlight ? sf::Color{64, 183, 159} : background);
            target.draw(tile);
            mark(target, game.at(position), center);
        }
    }

    if (const auto &line = game.winning_line()) {
        stroke(target, cell_center((*line)[0]), cell_center((*line)[2]), 6.f, paper);
    }
    text(target, font, game.outcome() == Outcome::InProgress ? "Click a cell to play" : "Press R to play again", 18,
         817.f, ink);
    text(target, font, "R / Backspace: restart    Esc: quit", 18, 852.f, ink);
}

} // namespace ttt::ui
