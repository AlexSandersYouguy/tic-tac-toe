#include "game.hpp"

#include <stdexcept>

namespace ttt {
namespace {

constexpr std::array<WinningLine, 8> winning_lines{{
    {{{0, 0}, {0, 1}, {0, 2}}},
    {{{1, 0}, {1, 1}, {1, 2}}},
    {{{2, 0}, {2, 1}, {2, 2}}},
    {{{0, 0}, {1, 0}, {2, 0}}},
    {{{0, 1}, {1, 1}, {2, 1}}},
    {{{0, 2}, {1, 2}, {2, 2}}},
    {{{0, 0}, {1, 1}, {2, 2}}},
    {{{0, 2}, {1, 1}, {2, 0}}},
}};

constexpr bool is_valid(Position position) noexcept {
    return position.row < Game::board_size && position.column < Game::board_size;
}

constexpr std::size_t index(Position position) noexcept {
    return position.row * Game::board_size + position.column;
}

} // namespace

Mark Game::at(Position position) const {
    if (!is_valid(position)) {
        throw std::out_of_range("Board position must be within [0, 3)");
    }
    return board_[index(position)];
}

bool Game::play(Position position) noexcept {
    if (!is_valid(position) || outcome_ != Outcome::InProgress || board_[index(position)] != Mark::Empty) {
        return false;
    }

    board_[index(position)] = current_player_;
    ++move_count_;
    update_outcome();
    if (outcome_ == Outcome::InProgress) {
        current_player_ = current_player_ == Mark::Cross ? Mark::Nought : Mark::Cross;
    }
    return true;
}

void Game::reset() noexcept {
    *this = Game{};
}

void Game::update_outcome() noexcept {
    for (const auto &line : winning_lines) {
        const auto mark = board_[index(line[0])];
        if (mark != Mark::Empty && mark == board_[index(line[1])] && mark == board_[index(line[2])]) {
            winning_line_ = line;
            outcome_ = mark == Mark::Cross ? Outcome::CrossWins : Outcome::NoughtWins;
            return;
        }
    }
    if (move_count_ == board_.size()) {
        outcome_ = Outcome::Draw;
    }
}

} // namespace ttt
