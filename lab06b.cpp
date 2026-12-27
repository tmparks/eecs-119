#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
    auto is_valid(const std::vector<int>& columns, int row, int column) -> bool {
        for (auto previous_row = 0; previous_row < row; ++previous_row) {
            const auto previous_column = columns.at(previous_row);
            if (previous_column == column
                || std::abs(previous_column - column)
                        == std::abs(previous_row - row)) {
                return false;
            }
        }
        return true;
    }

    // NOLINTNEXTLINE(misc-no-recursion)
    void solve(
            int board_size,
            int row,
            std::vector<int>& columns,
            std::vector<std::vector<int>>& solutions) {
        if (row == board_size) {
            solutions.push_back(columns);
            return;
        }

        for (auto column = 0; column < board_size; ++column) {
            if (!is_valid(columns, row, column)) { continue; }
            columns.at(row) = column;
            solve(board_size, row + 1, columns, solutions);
        }
    }
} // namespace

auto main() -> int {
    std::cout << "Enter board size N (4 recommended): ";
    auto board_size = 4;
    if (!(std::cin >> board_size) || board_size < 1) { return 1; }

    auto columns = std::vector<int>(board_size, -1);
    auto solutions = std::vector<std::vector<int>>();
    solve(board_size, 0, columns, solutions);

    std::cout << "Found " << solutions.size()
              << " solution(s) for N=" << board_size << '\n';
    for (const auto& solution : solutions) {
        for (auto row = 0; row < board_size; ++row) {
            for (auto column = 0; column < board_size; ++column) {
                std::cout << (solution.at(row) == column ? 'Q' : '.') << ' ';
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    return 0;
}
