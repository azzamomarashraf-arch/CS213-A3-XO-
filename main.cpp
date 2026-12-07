#include "BoardGame_Framework.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include <iostream>
#include <limits>
#include <memory>

template <typename T, typename BoardT, typename UIT>
void play_game() {
    auto ui = std::make_shared<UIT>();
    auto players = ui->setup_players();
    auto board = std::make_shared<BoardT>();

    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        std::cout << "\n===== Board Games =====\n"
            << "2. Numerical Tic-Tac-Toe\n"
            << "3. Memory Tic-Tac-Toe\n"
            << "0. Exit\n> ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (choice == 0) break;
        else if (choice == 2) play_game<int, NumericalBoard, NumericalConsoleUI>();
        else if (choice == 3) play_game<char, MemoryBoard, MemoryConsoleUI>();
        else std::cout << "Invalid choice.\n";
    }
    return 0;
}
