#include "test_support.hpp"
#include "ui/board_view.hpp"

#include <exception>
#include <iostream>
#include <limits>

int main() {
    try {
        using ttt::ui::BoardView;
        for (std::size_t row = 0; row < 3; ++row) {
            for (std::size_t column = 0; column < 3; ++column) {
                const auto hit = BoardView::cell_at(
                    {200.f + static_cast<float>(column) * 200.f, 290.f + static_cast<float>(row) * 200.f});
                CHECK(hit);
                CHECK(hit->row == row);
                CHECK(hit->column == column);
            }
        }
        CHECK(!BoardView::cell_at({99.f, 200.f}));
        CHECK(!BoardView::cell_at({200.f, 189.f}));
        CHECK(!BoardView::cell_at({700.f, 300.f}));
        CHECK(!BoardView::cell_at({200.f, 790.f}));
        CHECK(!BoardView::cell_at({300.f, 290.f}));
        CHECK(!BoardView::cell_at({200.f, 390.f}));
        CHECK(!BoardView::cell_at({200.f, 590.f}));
        CHECK(!BoardView::cell_at({500.f, 290.f}));
        CHECK(!BoardView::cell_at({100.f, 190.f}));
        CHECK(BoardView::cell_at({104.f, 194.f}));
        CHECK(BoardView::cell_at({695.f, 785.f}));
        CHECK(!BoardView::cell_at({696.f, 786.f}));
        CHECK(!BoardView::cell_at({std::numeric_limits<float>::quiet_NaN(), 300.f}));
        CHECK(!BoardView::cell_at({200.f, std::numeric_limits<float>::infinity()}));
        std::cout << "Board centers, edges and grid gaps passed\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
