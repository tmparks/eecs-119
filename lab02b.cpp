// Programming Assignment 2: Part Two

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

auto main() -> int {
    constexpr std::size_t output_precision = 8;
    double xValue = 0.0;
    std::cout << "Enter a value for x (0 < x <= 1): ";
    std::cin >> xValue;

    if (std::cin.fail()) {
        std::cerr << "Error: Invalid input. Please enter a numeric value for "
                     "x.\n";
        return 1;
    }

    if (xValue <= 0 || xValue > 1) {
        std::cerr << "Error: x must be greater than 0 and less than or equal "
                     "to 1.\n";
        return 1;
    }

    double I_x = 0.0; // The computed value of I(x)
    double term = 0.0; // The current term in the series
    const double tolerance = 1E-6; // Stopping condition for the term value
    const int max_iterations = 15; // Maximum number of iterations

    double x_power = 0.0; // x^(2n+1), initially for n=0
    double factorial = 0.0; // n! for current n

    bool stopped_due_to_small_term = false;

    // Initialize variables before the loop
    term = xValue; // The first term (n=0)
    x_power = xValue; // x^(2n+1), initially for n=0
    factorial = 1.0; // n! for current n

    for (int term_index = 0; term_index < max_iterations; ++term_index) {
        I_x += term;

        // Compute the next term in the series
        factorial *= (term_index + 1); // Update factorial for next n
        x_power *= xValue
                * xValue; // Update x_power for next n: x^(2n+1) = x^(2n-1+1) * x^2 (multiplying by x*x advances the exponent by 2)

        const int sign = (term_index % 2 == 0) ? -1 : 1;
        const double numerator = sign * x_power;
        const double denominator = factorial * ((2 * (term_index + 1)) + 1);
        term = numerator / denominator;

        if (std::abs(term) < tolerance) {
            stopped_due_to_small_term = true;
            break;
        }
    }

    if (stopped_due_to_small_term) {
        std::cout << "Stopped due to small term: " << term << '\n';
    }
    else {
        std::cout << "Stopped after reaching maximum iterations: "
                  << max_iterations << '\n';
    }

    std::cout << std::fixed
              << std::setprecision(static_cast<int>(output_precision));
    std::cout << "Computed value of I(" << xValue << ") = " << I_x << '\n';
    std::cout << "Last term computed: " << term << '\n';

    return 0;
}
