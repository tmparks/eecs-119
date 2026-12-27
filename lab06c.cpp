#include <iostream>

namespace {
    constexpr auto THRESHOLD = 100;
    constexpr auto OFFSET = 10;
    constexpr auto RECURSION_INCREMENT = 11;

    auto g(int value) -> int;

    // NOLINTNEXTLINE(misc-no-recursion)
    auto f(int value) -> int {
        if (value > THRESHOLD) { return value - OFFSET; }
        return g(f(value + RECURSION_INCREMENT));
    }

    // NOLINTNEXTLINE(misc-no-recursion)
    auto g(int value) -> int {
        if (value > THRESHOLD) { return value - OFFSET; }
        return f(g(value + RECURSION_INCREMENT));
    }
} // namespace

auto main() -> int {
    std::cout << "on what input would you like me to run the function\n";
    auto arg = 0;
    std::cin >> arg;
    std::cout << "f(" << arg << ") = " << f(arg) << '\n';
    return 0;
}
