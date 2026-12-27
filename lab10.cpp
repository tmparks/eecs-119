//* Write a C++20 program for the instructions in the file lab10.md
//* and follow the guidelines in the file style-cpp.md

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numbers>
#include <numeric>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

    constexpr std::size_t kTenCities = 10;
    constexpr std::size_t kAllCities = 50;
    constexpr std::size_t kDefaultTrials = 3;
    constexpr double kDefaultSeed = 0.123456;
    constexpr double kSeedTrialOffset = 0.1234;
    constexpr int kRngScale = 1048576;
    constexpr int kRngMultiplier = 1061;
    constexpr int kRngIncrement = 221589;
    constexpr int kEarthRadiusMiles = 3959;
    constexpr int kDegreesPerArc = 180;
    constexpr int kMinutesPerDegree = 60;
    constexpr int kOutputPrecision = 6;
    constexpr double kRightAngleDegrees = 90.0;

    struct Coordinate {
        int lon_deg{0};
        int lon_min{0};
        int lat_deg{0};
        int lat_min{0};
    };

    struct SeedRng {
    private:
        double state_{0.0};

    public:
        explicit SeedRng(double state) : state_(state) {}

        auto ran() -> double {
            const auto index =
                    static_cast<int>(
                            (static_cast<double>(kRngMultiplier)
                             * std::trunc(state_ * static_cast<double>(kRngScale)))
                            + static_cast<double>(kRngIncrement))
                    % kRngScale;
            state_ = static_cast<double>(index) / static_cast<double>(kRngScale);
            return state_;
        }

        auto integer(int upper_bound) -> int {
            return 1
                    + static_cast<int>(std::trunc(
                            ran() * static_cast<double>(upper_bound)));
        }
    };

    auto to_decimal_degrees(int degrees, int minutes) -> double {
        return static_cast<double>(degrees)
                + (static_cast<double>(minutes)
                   / static_cast<double>(kMinutesPerDegree));
    }

    auto degrees_to_radians(double degrees) -> double {
        return degrees
                * (std::numbers::pi_v<double>
                   / static_cast<double>(kDegreesPerArc));
    }

    auto build_distance_matrix(const std::vector<Coordinate>& coordinates)
            -> std::vector<std::vector<int>> {
        const auto city_count = coordinates.size();
        auto dist = std::vector<std::vector<int>>(
                city_count, std::vector<int>(city_count, 0));

        for (auto first_index = std::size_t{0}; first_index < city_count;
             ++first_index) {
            for (auto second_index = first_index + 1; second_index < city_count;
                 ++second_index) {
                auto lon1 = to_decimal_degrees(
                        coordinates.at(first_index).lon_deg,
                        coordinates.at(first_index).lon_min);
                auto lat1 = to_decimal_degrees(
                        coordinates.at(first_index).lat_deg,
                        coordinates.at(first_index).lat_min);
                auto lon2 = to_decimal_degrees(
                        coordinates.at(second_index).lon_deg,
                        coordinates.at(second_index).lon_min);
                auto lat2 = to_decimal_degrees(
                        coordinates.at(second_index).lat_deg,
                        coordinates.at(second_index).lat_min);

                const double first_angle =
                        degrees_to_radians(kRightAngleDegrees - lat1);
                const double second_angle =
                        degrees_to_radians(kRightAngleDegrees - lat2);
                const double longitude_angle =
                        degrees_to_radians(std::fabs(lon1 - lon2));

                double cos_angle =
                        (std::cos(first_angle) * std::cos(second_angle))
                        + (std::sin(first_angle) * std::sin(second_angle)
                           * std::cos(longitude_angle));
                cos_angle = std::clamp(cos_angle, -1.0, 1.0);

                const auto earth_radius = static_cast<double>(kEarthRadiusMiles);
                const double miles = std::acos(cos_angle) * earth_radius;
                const auto rounded = static_cast<int>(std::lround(miles));

                dist.at(first_index).at(second_index) = rounded;
                dist.at(second_index).at(first_index) = rounded;
            }
        }

        return dist;
    }

    auto tour_cost(
            const std::vector<int>& tour,
            const std::vector<std::vector<int>>& dist) -> int {
        auto cost = 0;
        const auto city_count = tour.size();

        for (auto index = std::size_t{0}; index < city_count; ++index) {
            const auto from_city = tour.at(index);
            const auto to_city = tour.at((index + 1) % city_count);
            cost += dist.at(from_city).at(to_city);
        }

        return cost;
    }

    auto two_opt(std::vector<int>& tour, const std::vector<std::vector<int>>& dist)
            -> void {
        const auto city_count = tour.size();

        if (city_count < 4) { return; }

        auto improved = true;

        while (improved) {
            improved = false;

            for (auto first_index = std::size_t{0}; first_index + 2 < city_count;
                 ++first_index) {
                for (auto second_index = first_index + 2;
                     second_index < city_count;
                     ++second_index) {
                    if (first_index == 0 && second_index + 1 == city_count) {
                        continue;
                    }

                    const auto from_first = tour.at(first_index);
                    const auto after_first = tour.at(first_index + 1);
                    const auto from_second = tour.at(second_index);
                    const auto after_second =
                            tour.at((second_index + 1) % city_count);

                    const auto delta = dist.at(from_first).at(from_second)
                            + dist.at(after_first).at(after_second)
                            - dist.at(from_first).at(after_first)
                            - dist.at(from_second).at(after_second);

                    if (delta < 0) {
                        std::reverse(
                                tour.begin()
                                        + static_cast<std::ptrdiff_t>(
                                                first_index + 1),
                                tour.begin()
                                        + static_cast<std::ptrdiff_t>(
                                                second_index + 1));
                        improved = true;
                        break;
                    }
                }

                if (improved) { break; }
            }
        }
    }

    auto random_tour(std::size_t city_count, SeedRng& rng) -> std::vector<int> {
        auto tour = std::vector<int>(city_count);
        std::iota(tour.begin(), tour.end(), 0);

        for (auto index = city_count - 1; index > 0; --index) {
            const auto random_index =
                    rng.integer(static_cast<int>(index + 1)) - 1;

            std::swap(
                    tour.at(index),
                    tour.at(static_cast<std::size_t>(random_index)));
        }

        return tour;
    }

    auto print_tour(const std::vector<int>& tour) -> void {
        for (const auto city : tour) { std::cout << (city + 1) << " "; }

        std::cout << '\n';
    }

    auto show_usage(std::string_view program_name) -> void {
        std::cout << "Usage: " << program_name
                  << " [seed] [city-count] [trials]\n"
                     "  seed        : floating point value between 0 and 1\n"
                     "  city-count  : 10 or 52 (default 52)\n"
                     "  trials      : number of random starts (default 3)\n";
    }

} // namespace

auto main(int argument_count, char* arguments[]) -> int {
    const std::span<char*> argument_list{
            arguments, static_cast<std::size_t>(argument_count)};
    const auto coordinates = std::vector<Coordinate>{
            {74, 1, 40, 47},   {75, 55, 42, 6},   {80, 0, 40, 27},
            {75, 15, 41, 34},  {82, 33, 35, 36},  {74, 39, 40, 21},
            {122, 54, 47, 2},  {81, 31, 41, 5},   {122, 10, 37, 26},
            {78, 38, 35, 47},  {75, 32, 39, 9},   {73, 56, 42, 49},
            {111, 56, 33, 26}, {131, 42, 55, 22}, {86, 18, 32, 21},
            {83, 19, 36, 51},  {77, 6, 38, 53},   {98, 29, 29, 25},
            {104, 59, 39, 45}, {121, 30, 38, 35}, {71, 23, 41, 53},
            {80, 9, 26, 0},    {84, 23, 33, 46},  {76, 18, 36, 51},
            {94, 23, 40, 24},  {91, 22, 39, 42},  {83, 3, 42, 20},
            {88, 26, 42, 35},  {92, 17, 30, 0},   {73, 52, 41, 9},
            {78, 14, 39, 37},  {93, 58, 44, 19},  {95, 23, 29, 45},
            {111, 37, 42, 39}, {74, 45, 41, 48},  {89, 39, 39, 49},
            {155, 5, 19, 44},  {86, 23, 35, 51},  {111, 40, 40, 14},
            {68, 0, 46, 52},   {106, 13, 41, 54}, {96, 55, 35, 20},
            {67, 6, 18, 23},   {110, 28, 40, 11}, {100, 4, 45, 44},
            {98, 52, 48, 7},   {91, 51, 33, 56},  {80, 50, 32, 41},
            {77, 9, 39, 5},    {120, 12, 45, 0},
    };

    if (argument_count > 4) {
        show_usage(argument_list.front());
        return 1;
    }

    auto seed = kDefaultSeed;
    auto city_count = kAllCities;
    auto trials = kDefaultTrials;

    if (argument_count >= 2) {
        seed = std::stod(argument_list[1]);

        if (seed <= 0.0 || seed >= 1.0) {
            std::cerr << "Seed must be greater than 0 and less than 1.\n";
            return 1;
        }
    }

    if (argument_count >= 3) {
        const auto parsed_city_count = std::stoi(argument_list[2]);

        if (!std::cmp_equal(parsed_city_count, kTenCities)
            && !std::cmp_equal(parsed_city_count, kAllCities)) {
            std::cerr << "City count must be " << kTenCities << " or "
                      << kAllCities << ".\n";
            return 1;
        }

        city_count = static_cast<std::size_t>(parsed_city_count);
    }

    if (argument_count == 4) {
        const int parsed_trials = std::stoi(argument_list[3]);
        if (parsed_trials < 1) {
            std::cerr << "Trials must be positive.\n";
            return 1;
        }
        trials = static_cast<std::size_t>(parsed_trials);
    }

    const auto active_coordinates = std::vector<Coordinate>(
            coordinates.begin(),
            coordinates.begin() + static_cast<std::ptrdiff_t>(city_count));

    const auto dist = build_distance_matrix(active_coordinates);

    std::cout << "Computed " << city_count << "-city distance matrix.\n";

    auto best_cost = std::numeric_limits<int>::max();
    auto best_tour = std::vector<int>{};

    for (auto trial_index = std::size_t{0}; trial_index < trials; ++trial_index) {
        const double trial_seed =
                seed + (static_cast<double>(trial_index) * kSeedTrialOffset);
        auto rng = SeedRng{trial_seed};

        auto tour = random_tour(city_count, rng);
        two_opt(tour, dist);

        const auto cost = tour_cost(tour, dist);

        std::cout << "Trial " << (trial_index + 1) << " seed=" << std::fixed
                  << std::setprecision(kOutputPrecision) << trial_seed
                  << " cost=" << cost << '\n';

        if (cost < best_cost) {
            best_cost = cost;
            best_tour = tour;
        }
    }

    std::cout << "Best cost = " << best_cost << '\n';
    std::cout << "Best tour (1-based city numbers):\n";
    print_tour(best_tour);

    return 0;
}
