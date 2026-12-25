// Programming Assignment 3: A simple interactive game

#include <iostream>

namespace {
constexpr int initial_stones = 21;
constexpr int minimum_move = 1;
constexpr int maximum_move = 3;
constexpr int stones_per_turn = 4;
} // namespace

auto main() -> int {
    int stones = initial_stones;

    std::cout << "Welcome to the Pick-up-stones game!\n";
    std::cout << "There are 21 stones in the pile.\n";
    std::cout << "You can pick 1, 2, or 3 stones on your turn.\n";
    std::cout << "The player who picks the last stone loses.\n";
    std::cout << "You will go first.\n";

    while (stones > 0) {
        // Player's turn
        int player_move = 0;
        while (true) {
            std::cout << "There are " << stones << " stones left.\n";
            std::cout << "How many stones do you want to pick (1, 2, or 3)? ";
            std::cin >> player_move;
            if (player_move >= minimum_move &&
                player_move <= maximum_move &&
                player_move <= stones) {
                break;
            }
        }

        stones -= player_move;
        if (stones == 0) {
            std::cout << "You picked the last stone. You lose!\n";
            break;
        }

        // Computer's turn
        int computer_move = (stones_per_turn - player_move) % stones_per_turn;
        if (computer_move == 0) {
            computer_move = minimum_move;
        }

        stones -= computer_move;
        std::cout << "Computer picks " << computer_move << " stone(s).\n";

        if (stones == 0) {
            std::cout << "Computer picked the last stone. Computer loses!\n";
            break;
        }
    }

    return 0;
}
