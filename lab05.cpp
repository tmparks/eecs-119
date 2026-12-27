// Write a C++ program for the instructions in the file lab05.md

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {
    constexpr int ROW_COUNT = 56;
    constexpr int COLUMN_COUNT = 130;
    using Page = std::vector<std::string>;

    struct GraphicsState {
        Page page{ROW_COUNT, std::string(COLUMN_COUNT, ' ')};
        double pen_row = 1.0;
        double pen_column = 1.0;
        double vertical_change = 0.0;
        double horizontal_change = 0.0;
    };

    void clear_page(GraphicsState& state) {
        for (int row_index = 0; row_index < ROW_COUNT; ++row_index) {
            state.page.at(row_index).assign(COLUMN_COUNT, ' ');
        }
    }

    void put_star(GraphicsState& state, double row, double column) {
        const int rounded_row = static_cast<int>(std::round(row));
        const int rounded_column = static_cast<int>(std::round(column));
        if (rounded_row >= 1 && rounded_row <= ROW_COUNT && rounded_column >= 1
            && rounded_column <= COLUMN_COUNT) {
            state.page.at(rounded_row - 1).at(rounded_column - 1) = '*';
        }
    }

    void print_page(const GraphicsState& state) {
        for (int row_index = ROW_COUNT - 1; row_index >= 0; --row_index) {
            std::cout << state.page.at(row_index) << '\n';
        }
    }

    void execute_move(GraphicsState& state) {
        double row = 0.0;
        double column = 0.0;
        if (std::cin >> row >> column) {
            state.pen_row = row;
            state.pen_column = column;
        }
    }

    void execute_step(GraphicsState& state) {
        double step_count = 0.0;
        if (!(std::cin >> step_count)) { return; }

        int steps = static_cast<int>(std::round(step_count));
        steps = std::max(steps, 0);
        for (int step_index = 0; step_index < steps; ++step_index) {
            state.pen_row += state.vertical_change;
            state.pen_column += state.horizontal_change;
            put_star(state, state.pen_row, state.pen_column);
        }
    }
} // namespace

auto main() -> int {
    GraphicsState state;
    clear_page(state);

    std::string token;
    while (std::cin >> token) {
        if (token.empty()) { continue; }

        const auto first_character = static_cast<unsigned char>(token.front());
        const char command = static_cast<char>(std::toupper(first_character));

        switch (command) {
        case 'M': {
            execute_move(state);
            break;
        }
        case 'V': {
            double vertical_change = 0.0;
            if (std::cin >> vertical_change) {
                state.vertical_change = vertical_change;
            }
            break;
        }
        case 'H': {
            double horizontal_change = 0.0;
            if (std::cin >> horizontal_change) {
                state.horizontal_change = horizontal_change;
            }
            break;
        }
        case 'S': execute_step(state); break;
        case 'P': print_page(state); break;
        case 'E': clear_page(state); break;
        default: break;
        }
    }

    return 0;
}
