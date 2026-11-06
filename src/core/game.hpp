#pragma once

#include <array>
#include <cstddef>
#include <optional>

namespace ttt {

enum class Mark { Empty, Cross, Nought };
enum class Outcome { InProgress, CrossWins, NoughtWins, Draw };

struct Position {
    std::size_t row;
    std::size_t column;
};

using WinningLine = std::array<Position, 3>;

// Owns the rules and the only mutable board. No windowing or rendering types.
class Game {
  public:
    static constexpr std::size_t board_size = 3;

    [[nodiscard]] Mark at(Position position) const;
    [[nodiscard]] Mark current_player() const noexcept { return current_player_; }
    [[nodiscard]] Outcome outcome() const noexcept { return outcome_; }
    [[nodiscard]] const std::optional<WinningLine> &winning_line() const noexcept { return winning_line_; }
    [[nodiscard]] std::size_t move_count() const noexcept { return move_count_; }

    // Invalid, occupied and post-game moves return false without changing state.
    [[nodiscard]] bool play(Position position) noexcept;
    void reset() noexcept;

  private:
    void update_outcome() noexcept;

    std::array<Mark, board_size * board_size> board_{};
    Mark current_player_ = Mark::Cross;
    Outcome outcome_ = Outcome::InProgress;
    std::optional<WinningLine> winning_line_;
    std::size_t move_count_ = 0;
};

} // namespace ttt
