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
            {.lon_deg = 74, .lon_min = 1, .lat_deg = 40, .lat_min = 47},
            {.lon_deg = 75, .lon_min = 55, .lat_deg = 42, .lat_min = 6},
            {.lon_deg = 80, .lon_min = 0, .lat_deg = 40, .lat_min = 27},
            {.lon_deg = 75, .lon_min = 15, .lat_deg = 41, .lat_min = 34},
            {.lon_deg = 82, .lon_min = 33, .lat_deg = 35, .lat_min = 36},
            {.lon_deg = 74, .lon_min = 39, .lat_deg = 40, .lat_min = 21},
            {.lon_deg = 122, .lon_min = 54, .lat_deg = 47, .lat_min = 2},
            {.lon_deg = 81, .lon_min = 31, .lat_deg = 41, .lat_min = 5},
            {.lon_deg = 122, .lon_min = 10, .lat_deg = 37, .lat_min = 26},
            {.lon_deg = 78, .lon_min = 38, .lat_deg = 35, .lat_min = 47},
            {.lon_deg = 75, .lon_min = 32, .lat_deg = 39, .lat_min = 9},
            {.lon_deg = 73, .lon_min = 56, .lat_deg = 42, .lat_min = 49},
            {.lon_deg = 111, .lon_min = 56, .lat_deg = 33, .lat_min = 26},
            {.lon_deg = 131, .lon_min = 42, .lat_deg = 55, .lat_min = 22},
            {.lon_deg = 86, .lon_min = 18, .lat_deg = 32, .lat_min = 21},
            {.lon_deg = 83, .lon_min = 19, .lat_deg = 36, .lat_min = 51},
            {.lon_deg = 77, .lon_min = 6, .lat_deg = 38, .lat_min = 53},
            {.lon_deg = 98, .lon_min = 29, .lat_deg = 29, .lat_min = 25},
            {.lon_deg = 104, .lon_min = 59, .lat_deg = 39, .lat_min = 45},
            {.lon_deg = 121, .lon_min = 30, .lat_deg = 38, .lat_min = 35},
            {.lon_deg = 71, .lon_min = 23, .lat_deg = 41, .lat_min = 53},
            {.lon_deg = 80, .lon_min = 9, .lat_deg = 26, .lat_min = 0},
            {.lon_deg = 84, .lon_min = 23, .lat_deg = 33, .lat_min = 46},
            {.lon_deg = 76, .lon_min = 18, .lat_deg = 36, .lat_min = 51},
            {.lon_deg = 94, .lon_min = 23, .lat_deg = 40, .lat_min = 24},
            {.lon_deg = 91, .lon_min = 22, .lat_deg = 39, .lat_min = 42},
            {.lon_deg = 83, .lon_min = 3, .lat_deg = 42, .lat_min = 20},
            {.lon_deg = 88, .lon_min = 26, .lat_deg = 42, .lat_min = 35},
            {.lon_deg = 92, .lon_min = 17, .lat_deg = 30, .lat_min = 0},
            {.lon_deg = 73, .lon_min = 52, .lat_deg = 41, .lat_min = 9},
            {.lon_deg = 78, .lon_min = 14, .lat_deg = 39, .lat_min = 37},
            {.lon_deg = 93, .lon_min = 58, .lat_deg = 44, .lat_min = 19},
            {.lon_deg = 95, .lon_min = 23, .lat_deg = 29, .lat_min = 45},
            {.lon_deg = 111, .lon_min = 37, .lat_deg = 42, .lat_min = 39},
            {.lon_deg = 74, .lon_min = 45, .lat_deg = 41, .lat_min = 48},
            {.lon_deg = 89, .lon_min = 39, .lat_deg = 39, .lat_min = 49},
            {.lon_deg = 155, .lon_min = 5, .lat_deg = 19, .lat_min = 44},
            {.lon_deg = 86, .lon_min = 23, .lat_deg = 35, .lat_min = 51},
            {.lon_deg = 111, .lon_min = 40, .lat_deg = 40, .lat_min = 14},
            {.lon_deg = 68, .lon_min = 0, .lat_deg = 46, .lat_min = 52},
            {.lon_deg = 106, .lon_min = 13, .lat_deg = 41, .lat_min = 54},
            {.lon_deg = 96, .lon_min = 55, .lat_deg = 35, .lat_min = 20},
            {.lon_deg = 67, .lon_min = 6, .lat_deg = 18, .lat_min = 23},
            {.lon_deg = 110, .lon_min = 28, .lat_deg = 40, .lat_min = 11},
            {.lon_deg = 100, .lon_min = 4, .lat_deg = 45, .lat_min = 44},
            {.lon_deg = 98, .lon_min = 52, .lat_deg = 48, .lat_min = 7},
            {.lon_deg = 91, .lon_min = 51, .lat_deg = 33, .lat_min = 56},
            {.lon_deg = 80, .lon_min = 50, .lat_deg = 32, .lat_min = 41},
            {.lon_deg = 77, .lon_min = 9, .lat_deg = 39, .lat_min = 5},
            {.lon_deg = 120, .lon_min = 12, .lat_deg = 45, .lat_min = 0},
    };

    if (argument_count > 4) {
        show_usage(argument_list.front());
        return 1;
    }

    auto seed = kDefaultSeed;
    auto city_count = kAllCities;
    auto trials = kDefaultTrials;

    if (argument_count >= 2) {
        seed = std::stod(argument_list.subspan(1).front());

        if (seed <= 0.0 || seed >= 1.0) {
            std::cerr << "Seed must be greater than 0 and less than 1.\n";
            return 1;
        }
    }

    if (argument_count >= 3) {
        const auto parsed_city_count =
                std::stoi(argument_list.subspan(2).front());

        if (!std::cmp_equal(parsed_city_count, kTenCities)
            && !std::cmp_equal(parsed_city_count, kAllCities)) {
            std::cerr << "City count must be " << kTenCities << " or "
                      << kAllCities << ".\n";
            return 1;
        }

        city_count = static_cast<std::size_t>(parsed_city_count);
    }

    if (argument_count == 4) {
        const int parsed_trials = std::stoi(argument_list.subspan(3).front());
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
