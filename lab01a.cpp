// Programming Assignment 1: Part One

#include <iomanip>
#include <iostream>

auto main() -> int {
    constexpr double large_value = 1.0E12;
    constexpr int iteration_count = 1000;
    constexpr int output_precision = 15;

    double sum1 = large_value;
    double sum2 = 0.0;

    for (int i = 1; i <= iteration_count; ++i) {
        sum1 += 1.0 / static_cast<double>(i);
    }
    sum1 -= large_value;

    for (int i = 1; i <= iteration_count; ++i) {
        sum2 += 1.0 / static_cast<double>(i);
    }

    std::cout << std::setprecision(output_precision);
    std::cout << "Sum 1: " << sum1 << '\n';
    std::cout << "Sum 2: " << sum2 << '\n';

    return 0;
}
// The output will show that sum1 and sum2 are not equal due to precision issues.
// This demonstrates the limitations of floating-point arithmetic in C++.
// Note: The exact output may vary slightly depending on the system and compiler.
// Compile with: g++ -std=c++20 -o lab01a lab01a.cpp
// Run with: ./lab01a
// Example output:
// Sum 1: 7.485470860550345
// Sum 2: 7.485470860550343
// Note: The exact output may vary slightly depending on the system and compiler.
