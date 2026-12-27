// Programming Assignment 3: A simulation of a predator prey system

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace {
    constexpr double rabbit_birth_rate = 0.2;
    constexpr double rabbit_starvation_rate = 0.00002;
    constexpr double rabbit_predation_numerator = 45.0;
    constexpr double rabbit_predation_denominator = 10000.0;
    constexpr double coyote_birth_rate = 0.08;
    constexpr double coyote_starvation_rabbits = 250.0;
    constexpr double population_scale = 100.0;
    constexpr double coyote_scale = 2.0;
    constexpr double initial_rabbits = 10.0;
    constexpr double initial_coyotes = 10.0;
    constexpr int max_months = 300;
    constexpr int coyote_introduction_month = 50;
    constexpr double change_threshold = 0.01;
} // namespace

namespace {
    struct Population {
        double rabbits;
        double coyotes;
    };

    auto newrabbits(double oldrabbits, double oldcoyotes) -> double {
        const double births = rabbit_birth_rate * oldrabbits;
        const double starvation_deaths =
                rabbit_starvation_rate * oldrabbits * oldrabbits;
        const double other_deaths = oldcoyotes * oldrabbits
                * rabbit_predation_numerator / rabbit_predation_denominator;
        return oldrabbits + births - starvation_deaths - other_deaths;
    }

    auto newcoyotes(double oldrabbits, double oldcoyotes) -> double {
        const double births = coyote_birth_rate * oldcoyotes;
        const double starvation_deaths =
                oldcoyotes * (coyote_starvation_rabbits / oldrabbits);
        return oldcoyotes + births - starvation_deaths;
    }

    //* Print a line of the form:
    //* if rabbit blanks < coyote blanks:  m |        'r'        'c'
    //* if rabbit blanks > coyote blanks:  m |        'c'        'r'
    //* if rabbit blanks == coyote blanks: m |             'x'
    //* Remember that the 'r' or 'c' character replaces a blank!
    void printline(int month, Population population) {
        const int rabbit_blanks = static_cast<int>(
                std::round(population.rabbits / population_scale));
        const int coyote_blanks =
                static_cast<int>(std::round(population.coyotes * coyote_scale));
        std::cout << std::setw(4) << month << " |";
        if (rabbit_blanks < coyote_blanks) {
            std::cout << std::string(rabbit_blanks, ' ') << 'r'
                      << std::string(coyote_blanks - rabbit_blanks - 1, ' ')
                      << 'c' << '\n';
        }
        else if (rabbit_blanks > coyote_blanks) {
            std::cout << std::string(coyote_blanks, ' ') << 'c'
                      << std::string(rabbit_blanks - coyote_blanks - 1, ' ')
                      << 'r' << '\n';
        }
        else { std::cout << std::string(rabbit_blanks, ' ') << 'x' << '\n'; }
    }
} // namespace

auto main() -> int {
    double rabbits = initial_rabbits;
    double coyotes = 0.0; // Initial coyote population

    std::cout << "Month | Population" << '\n';
    std::cout << "-------------------" << '\n';

    for (int month = 0; month <= max_months; ++month) {
        if (month % 3 == 0) {
            printline(month, Population{.rabbits = rabbits, .coyotes = coyotes});
        }

        //* Introduce coyotes in month 50
        if (month == coyote_introduction_month) { coyotes = initial_coyotes; }
        const double new_rabbits = newrabbits(rabbits, coyotes);
        const double new_coyotes = newcoyotes(rabbits, coyotes);
        const double rabbit_change = new_rabbits - rabbits;
        const double coyote_change = new_coyotes - coyotes;
        rabbits = new_rabbits;
        coyotes = new_coyotes;
        rabbits = std::max(rabbits, 0.0);
        coyotes = std::max(coyotes, 0.0);
        if (month > 0) {
            if (std::abs(rabbit_change) / rabbits < change_threshold
                && std::abs(coyote_change) / coyotes < change_threshold) {
                break;
            }
        }
    }
    std::cout << "Final populations after simulation:" << '\n';
    std::cout << "Rabbits: " << std::fixed << std::setprecision(2) << rabbits
              << '\n';
    std::cout << "Coyotes: " << std::fixed << std::setprecision(2) << coyotes
              << '\n';
    return 0;
}
