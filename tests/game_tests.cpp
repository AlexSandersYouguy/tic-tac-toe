#include "core/game.hpp"
#include "test_support.hpp"

#include <array>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>

namespace {

using ttt::Game;
using ttt::Mark;
using ttt::Outcome;
using ttt::Position;

Position position(std::size_t index) {
    return {index / 3, index % 3};
}

void play(Game &game, std::initializer_list<std::size_t> moves) {
    for (const auto move : moves) {
        CHECK(game.play(position(move)));
    }
}

void check_same(const Game &actual, const Game &expected) {
    CHECK(actual.current_player() == expected.current_player());
    CHECK(actual.outcome() == expected.outcome());
    CHECK(actual.move_count() == expected.move_count());
    CHECK(actual.winning_line().has_value() == expected.winning_line().has_value());
    if (actual.winning_line()) {
        for (std::size_t i = 0; i < 3; ++i) {
            CHECK((*actual.winning_line())[i].row == (*expected.winning_line())[i].row);
            CHECK((*actual.winning_line())[i].column == (*expected.winning_line())[i].column);
        }
    }
    for (std::size_t i = 0; i < 9; ++i) {
        CHECK(actual.at(position(i)) == expected.at(position(i)));
    }
}

void basic_rules() {
    Game game;
    CHECK(game.current_player() == Mark::Cross);
    CHECK(game.outcome() == Outcome::InProgress);
    CHECK(game.move_count() == 0);
    CHECK(!game.winning_line());
    for (std::size_t i = 0; i < 9; ++i) {
        CHECK(game.at(position(i)) == Mark::Empty);
    }

    const Game initial = game;
    CHECK(!game.play({3, 0}));
    CHECK(!game.play({0, 3}));
    CHECK(!game.play({std::numeric_limits<std::size_t>::max(), 0}));
    check_same(game, initial);
    bool threw = false;
    try {
        (void)game.at({0, 3});
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    CHECK(game.play({1, 1}));
    CHECK(game.at({1, 1}) == Mark::Cross);
    CHECK(game.current_player() == Mark::Nought);
    const Game after_cross = game;
    CHECK(!game.play({1, 1}));
    check_same(game, after_cross);
    CHECK(game.play({0, 0}));
    CHECK(game.at({0, 0}) == Mark::Nought);
    CHECK(game.current_player() == Mark::Cross);
    CHECK(game.move_count() == 2);
    game.reset();
    check_same(game, initial);
}

void all_winning_lines() {
    constexpr std::array<std::array<std::size_t, 3>, 8> lines{{
        {{0, 1, 2}},
        {{3, 4, 5}},
        {{6, 7, 8}},
        {{0, 3, 6}},
        {{1, 4, 7}},
        {{2, 5, 8}},
        {{0, 4, 8}},
        {{2, 4, 6}},
    }};
    for (const auto &line : lines) {
        std::array<std::size_t, 6> others{};
        std::size_t next = 0;
        for (std::size_t cell = 0; cell < 9; ++cell) {
            if (cell != line[0] && cell != line[1] && cell != line[2]) {
                others[next++] = cell;
            }
        }
        Game cross;
        play(cross, {line[0], others[0], line[1], others[1], line[2]});
        CHECK(cross.outcome() == Outcome::CrossWins);
        CHECK(cross.winning_line());

        // Choose three opposing marks which do not already complete a line.
        bool tested_nought = false;
        for (std::size_t i = 2; i < others.size() && !tested_nought; ++i) {
            Game nought;
            play(nought, {others[0], line[0], others[1], line[1], others[i]});
            if (nought.outcome() == Outcome::InProgress) {
                CHECK(nought.play(position(line[2])));
                CHECK(nought.outcome() == Outcome::NoughtWins);
                CHECK(nought.winning_line());
                tested_nought = true;
            }
        }
        CHECK(tested_nought);
    }
}

void endings_and_reset() {
    Game game;
    play(game, {0, 1, 2, 4, 3, 5, 7, 6, 8});
    CHECK(game.outcome() == Outcome::Draw);
    CHECK(!game.winning_line());
    game.reset();
    check_same(game, Game{});

    // A win on move nine takes precedence over a full-board draw.
    play(game, {0, 1, 4, 2, 5, 3, 6, 7, 8});
    CHECK(game.move_count() == 9);
    CHECK(game.outcome() == Outcome::CrossWins);
    game.reset();
    check_same(game, Game{});

    play(game, {0, 3, 1, 4, 8, 5});
    CHECK(game.outcome() == Outcome::NoughtWins);
    const Game finished = game;
    CHECK(!game.play({2, 0}));
    check_same(game, finished);
    game.reset();
    check_same(game, Game{});
}

struct Counts {
    std::size_t crosses = 0;
    std::size_t noughts = 0;
    std::size_t draws = 0;
};

void enumerate_games(const Game &game, Counts &counts) {
    if (game.outcome() != Outcome::InProgress) {
        if (game.outcome() == Outcome::CrossWins) {
            ++counts.crosses;
        } else if (game.outcome() == Outcome::NoughtWins) {
            ++counts.noughts;
        } else {
            ++counts.draws;
        }
        if (const auto &line = game.winning_line()) {
            const auto winner = game.outcome() == Outcome::CrossWins ? Mark::Cross : Mark::Nought;
            for (const auto cell : *line) {
                CHECK(game.at(cell) == winner);
            }
        } else {
            CHECK(game.outcome() == Outcome::Draw);
            CHECK(game.move_count() == 9);
        }
        for (std::size_t i = 0; i < 9; ++i) {
            Game finished = game;
            CHECK(!finished.play(position(i)));
            check_same(finished, game);
        }
        return;
    }

    for (std::size_t i = 0; i < 9; ++i) {
        if (game.at(position(i)) == Mark::Empty) {
            Game child = game;
            CHECK(child.play(position(i)));
            CHECK(child.move_count() == game.move_count() + 1);
            CHECK(child.at(position(i)) == game.current_player());
            enumerate_games(child, counts);
        }
    }
}

} // namespace

int main() {
    try {
        basic_rules();
        all_winning_lines();
        endings_and_reset();
        Counts counts;
        enumerate_games(Game{}, counts);
        // Known distribution of all legal move sequences, stopping at a win.
        CHECK(counts.crosses == 131184);
        CHECK(counts.noughts == 77904);
        CHECK(counts.draws == 46080);
        std::cout << "All rules passed; 255168 complete games checked\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
