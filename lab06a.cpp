#include <algorithm>
#include <iostream>
#include <vector>

namespace {
    constexpr auto MAX_SIZE = 15;

    void quicksort(std::vector<int>& values, int low, int high) { // NOLINT(misc-no-recursion)
        if (low >= high) { return; }

        auto left = low + 1;
        auto right = high;
        const auto pivot = values.at(low);

        while (true) {
            while (left <= high && values.at(left) < pivot) { ++left; }
            while (right > low && values.at(right) > pivot) { --right; }
            if (left >= right) { break; }

            std::swap(values.at(left), values.at(right));
            ++left;
            --right;
        }

        std::swap(values.at(low), values.at(right));
        quicksort(values, low, right - 1);
        quicksort(values, right + 1, high);
    }
} // namespace

auto main() -> int {
    std::cout << "I can sort arrays of size up to " << MAX_SIZE << '\n';
    std::cout << "how large an array would you like me to sort? " << '\n';

    auto array_size = 0;
    std::cin >> array_size;
    if (array_size > MAX_SIZE || array_size < 1) {
        std::cout << "Invalid size" << '\n';
        return 1;
    }

    auto values = std::vector<int>(array_size);
    std::cout << "now enter the elements of your array, all on one line " << '\n';
    for (auto index = 0; index < array_size; ++index) {
        std::cin >> values.at(index);
    }

    quicksort(values, 0, array_size - 1);
    std::cout << "sorted numbers are " << '\n';
    for (auto index = 0; index < array_size; ++index) {
        std::cout << values.at(index) << ' ';
    }
    std::cout << '\n';
    return 0;
}
