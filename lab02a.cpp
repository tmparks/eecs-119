// Programming Assignment 2: Part One

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>      // For std::stringstream

auto main() -> int {
    std::ifstream inputFile("lab02a.txt"); // Change to your input file
    if (!inputFile) {
        std::cerr << "Error opening file.\n";
        return 1;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        std::istringstream lineStream(line);
        std::string word;
        std::size_t maxLength = 0;

        while (lineStream >> word) {
            maxLength = std::max(word.length(), maxLength);
        }

        std::cout << maxLength << '\n';
    }

    return 0;
}
