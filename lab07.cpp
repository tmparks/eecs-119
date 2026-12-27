//* Write a C++ program for the instructions in the file lab07.md

//* Expand the program in lab07.cpp to implement Part Four
//* of the instructions in the file lab07.md

//* Fix the errors in the file lab07.cpp

#include <algorithm>
#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace lab07 { namespace {

    constexpr int kMaxRows = 100;
    constexpr int kMaxColumns = 100;
    constexpr int kRegionCodeOffset = 1000;
    constexpr int kSmallRegionMaximum = 20;
    constexpr int kMediumRegionMaximum = 40;
    constexpr int kLargeRegionMaximum = 80;

    struct PictureData {
        int row_count = 0;
        int column_count = 0;
        std::vector<std::vector<int>> picture = std::vector<std::vector<int>>(
                kMaxRows, std::vector<int>(kMaxColumns, 0));
        std::vector<std::vector<bool>> visited = std::vector<std::vector<bool>>(
                kMaxRows, std::vector<bool>(kMaxColumns, false));
    };

    struct RegionAnalysis {
        std::vector<int> sizes;
        std::vector<bool> edge_regions;
    };

    constexpr auto in_bounds(const PictureData& data, int row, int column)
            -> bool {
        return row >= 0 && row < data.row_count && column >= 0
                && column < data.column_count;
    }

    constexpr auto neighbors(int row, int column)
            -> std::array<std::pair<int, int>, 4> {
        return {
                {{row - 1, column},
                 {row + 1, column},
                 {row, column - 1},
                 {row, column + 1}}};
    }

    auto region_touches_edge(const PictureData& data, int region_code) -> bool {
        for (int region_row = 0; region_row < data.row_count; ++region_row) {
            for (int region_column = 0; region_column < data.column_count;
                 ++region_column) {
                if (data.picture.at(region_row).at(region_column) != region_code) {
                    continue;
                }
                if (region_row == 0 || region_row == data.row_count - 1
                    || region_column == 0
                    || region_column == data.column_count - 1) {
                    return true;
                }
            }
        }
        return false;
    }

    auto read_picture(PictureData& data) -> void {
        std::cout << "Enter number of rows: ";
        std::cin >> data.row_count;
        std::cout << "Enter number of columns: ";
        std::cin >> data.column_count;
        std::cin.ignore();

        for (int row = 0; row < data.row_count; ++row) {
            std::string line;
            std::getline(std::cin, line);
            const int usable_columns =
                    std::min(data.column_count, static_cast<int>(line.size()));
            for (int column = 0; column < usable_columns; ++column) {
                data.picture.at(row).at(column) =
                        (line.at(column) == '*' ? 1 : 0);
            }
        }
    }

    auto print_picture(const PictureData& data) -> void {
        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                std::cout << (data.picture.at(row).at(column) == 1 ? '*' : '-');
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    auto flood_fill(PictureData& data, const std::pair<int, int>& start, int region_id)
            -> int {
        int size = 0;
        std::queue<std::pair<int, int>> pending;
        pending.emplace(start);

        while (!pending.empty()) {
            const auto [row, column] = pending.front();
            pending.pop();

            if (!in_bounds(data, row, column) || data.visited.at(row).at(column)
                || data.picture.at(row).at(column) == 0) {
                continue;
            }

            data.visited.at(row).at(column) = true;
            data.picture.at(row).at(column) = region_id;
            ++size;

            for (const auto [neighbor_row, neighbor_column] :
                 neighbors(row, column)) {
                pending.emplace(neighbor_row, neighbor_column);
            }
        }

        return size;
    }

    auto analyze_regions(PictureData& data) -> RegionAnalysis {
        RegionAnalysis analysis;
        int region_id = 1;

        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                if (data.picture.at(row).at(column) != 1
                    || data.visited.at(row).at(column)) {
                    continue;
                }

                const int region_code = region_id + kRegionCodeOffset;
                const int size = flood_fill(data, {row, column}, region_code);
                analysis.sizes.push_back(size);
                analysis.edge_regions.push_back(
                        region_touches_edge(data, region_code));
                ++region_id;
            }
        }

        return analysis;
    }

    auto seed_region_spaces(
            const PictureData& data,
            int region_code,
            std::vector<std::vector<bool>>& seen,
            std::queue<std::pair<int, int>>& pending) -> void {
        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                if (data.picture.at(row).at(column) != region_code) {
                    continue;
                }
                for (const auto [neighbor_row, neighbor_column] :
                     neighbors(row, column)) {
                    if (!in_bounds(data, neighbor_row, neighbor_column)) {
                        continue;
                    }
                    if (data.picture.at(neighbor_row).at(neighbor_column) != 0
                        || seen.at(neighbor_row).at(neighbor_column)) {
                        continue;
                    }
                    seen.at(neighbor_row).at(neighbor_column) = true;
                    pending.emplace(neighbor_row, neighbor_column);
                }
            }
        }
    }

    auto exterior_space_reaches_border(
            const PictureData& data,
            std::vector<std::vector<bool>>& seen,
            std::queue<std::pair<int, int>>& pending) -> bool {
        while (!pending.empty()) {
            const auto [row, column] = pending.front();
            pending.pop();

            if (row == 0 || row == data.row_count - 1 || column == 0
                || column == data.column_count - 1) {
                return true;
            }

            for (const auto [neighbor_row, neighbor_column] :
                 neighbors(row, column)) {
                if (!in_bounds(data, neighbor_row, neighbor_column)) {
                    continue;
                }
                if (seen.at(neighbor_row).at(neighbor_column)) { continue; }
                if (data.picture.at(neighbor_row).at(neighbor_column) != 0) {
                    continue;
                }
                seen.at(neighbor_row).at(neighbor_column) = true;
                pending.emplace(neighbor_row, neighbor_column);
            }
        }

        return false;
    }

    auto is_enclosed_region(const PictureData& data, int region_code) -> bool {
        std::vector<std::vector<bool>> seen(
                data.row_count, std::vector<bool>(data.column_count, false));
        std::queue<std::pair<int, int>> pending;
        seed_region_spaces(data, region_code, seen, pending);
        return !exterior_space_reaches_border(data, seen, pending);
    }

    auto print_by_size(
            const PictureData& data,
            const RegionAnalysis& analysis,
            int lower_bound,
            int upper_bound,
            bool infinity = false) -> void {
        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                const int region_id =
                        data.picture.at(row).at(column) - kRegionCodeOffset;
                if (region_id > 0
                    && std::cmp_less_equal(region_id, analysis.sizes.size())) {
                    const int size = analysis.sizes.at(region_id - 1);
                    const bool matches = infinity
                            ? size > lower_bound
                            : (size >= lower_bound && size <= upper_bound);
                    if (matches) {
                        std::cout << '*';
                        continue;
                    }
                }
                std::cout << '-';
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    auto print_enclosed_regions(PictureData& data, const RegionAnalysis& analysis)
            -> void {
        std::vector<int> surrounded_region_ids;
        for (int index = 0; std::cmp_less(index, analysis.sizes.size()); ++index) {
            if (analysis.edge_regions.at(index)) { continue; }
            const int region_code = index + 1 + kRegionCodeOffset;
            if (is_enclosed_region(data, region_code)) {
                surrounded_region_ids.push_back(region_code);
            }
        }

        std::vector<std::vector<char>> enclosed_picture(
                data.row_count, std::vector<char>(data.column_count, '-'));
        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                const int region_code = data.picture.at(row).at(column);
                if (std::ranges::find(surrounded_region_ids, region_code)
                    != surrounded_region_ids.end()) {
                    enclosed_picture.at(row).at(column) = '*';
                }
            }
        }

        for (int row = 0; row < data.row_count; ++row) {
            for (int column = 0; column < data.column_count; ++column) {
                std::cout << enclosed_picture.at(row).at(column);
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

}} // namespace lab07

auto main() -> int {
    lab07::PictureData data;

    lab07::read_picture(data);

    std::cout << "\nOriginal Picture:\n";
    lab07::print_picture(data);

    const lab07::RegionAnalysis analysis = lab07::analyze_regions(data);

    std::cout << "Part 1: Number of distinct dark regions: "
              << analysis.sizes.size() << "\n\n";

    int edge_count = 0;
    for (const bool touches_edge : analysis.edge_regions) {
        if (touches_edge) { ++edge_count; }
    }
    std::cout << "Part 2: Number of regions touching the edge: " << edge_count
              << "\n\n";

    std::cout << "Part 3: Pictures by region size:\n\n";
    std::cout << "Regions with 1-20 pixels:\n";
    lab07::print_by_size(data, analysis, 1, lab07::kSmallRegionMaximum);
    std::cout << "Regions with 21-40 pixels:\n";
    lab07::print_by_size(
            data,
            analysis,
            lab07::kSmallRegionMaximum + 1,
            lab07::kMediumRegionMaximum);
    std::cout << "Regions with 41-80 pixels:\n";
    lab07::print_by_size(
            data,
            analysis,
            lab07::kMediumRegionMaximum + 1,
            lab07::kLargeRegionMaximum);
    std::cout << "Regions with 80+ pixels:\n";
    lab07::print_by_size(data, analysis, lab07::kLargeRegionMaximum, 0, true);

    std::cout << "Part 4: Regions totally surrounded by another dark region:\n";
    lab07::print_enclosed_regions(data, analysis);

    return 0;
}
