#include <iostream>
#include <memory>
#include <vector>
#include "BoardGame_Framework.h"
#include "Individual_Games_Rest.h"
#include "Misere_Game.h"
#include "FourByFour_Game.h"
#include "Group_Games.h"
#include "Group_Games_9_10_12.h"

int choose_opponent_type() {
    std::cout << "Choose Player 2 Type (1: Human, 2: Random AI, 3: Smart AI): ";
    int p;
    std::cin >> p;
    return p;
}

int main() {
    while (true) {
        std::cout << "\n==============================================\n";
        std::cout << "    CS213 Board Game Suite - All Games Menu\n";
        std::cout << "==============================================\n";
        std::cout << " 1. SUS (Student 1)\n";
        std::cout << " 2. Four-in-a-row (Student 1)\n";
        std::cout << " 3. 5x5 Tic-Tac-Toe (Student 2)\n";
        std::cout << " 4. Word Tic-Tac-Toe (Student 2)\n";
        std::cout << " 5. Misere Tic-Tac-Toe (Student 3)\n";
        std::cout << " 6. Diamond Tic-Tac-Toe (Student 3)\n";
        std::cout << " 7. 4x4 Tic-Tac-Toe (Student 4)\n";
        std::cout << " 8. Pyramid Tic-Tac-Toe (Student 4)\n";
        std::cout << " 9. Numerical Tic-Tac-Toe (Group)\n";
        std::cout << "10. Obstacles Tic-Tac-Toe (Group)\n";
        std::cout << "11. Infinity Tic-Tac-Toe (Group)\n";
        std::cout << "12. Ultimate Tic-Tac-Toe (Group)\n";
        std::cout << "13. Memory Tic-Tac-Toe (Group)\n";
        std::cout << " 0. Exit\n";
        std::cout << "Select Game (0-13): ";

        int choice;
        if (!(std::cin >> choice) || choice == 0) break;

        if (choice == 1) {
            auto board = std::make_shared<SUSBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("SUS", 3);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player S", 'S', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player U", 'U', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random U", 'U');
            else players[1] = std::make_shared<SUSMinimaxPlayer>("Smart AI U", 'U', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 2) {
            auto board = std::make_shared<FourInARowBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Four-in-a-row", 6);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O');
            else players[1] = std::make_shared<FourInARowAIPlayer>("Smart AI O", 'O', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 3) {
            auto board = std::make_shared<FiveByFiveBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("5x5 Tic-Tac-Toe", 5);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O');
            else players[1] = std::make_shared<FiveByFiveAIPlayer>("Smart AI O", 'O', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 4) {
            auto board = std::make_shared<WordBoard>("dic.txt");
            auto ui = std::make_shared<WordConsoleUI>();
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player 1", 'A', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'B', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random", 'R');
            else players[1] = std::make_shared<WordAIPlayer>("Smart Word AI", board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 5) {
            auto board = std::make_shared<MisereBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Misere Tic-Tac-Toe", 3);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O');
            else players[1] = std::make_shared<MisereMinimaxPlayer>("Smart AI O", 'O', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 6) {
            auto board = std::make_shared<DiamondBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Diamond Tic-Tac-Toe", 5);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O');
            else players[1] = std::make_shared<DiamondAIPlayer>("Smart AI O", 'O', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 7) {
            auto board = std::make_shared<FourByFourBoard>();
            auto ui = std::make_shared<FourByFourConsoleUI>();
            std::vector<std::shared_ptr<bgf::Player<char>>> players = {
                std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN),
                std::make_shared<bgf::RandomPlayer<char>>("AI O", 'O')
            };
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 8) {
            auto board = std::make_shared<PyramidBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Pyramid Tic-Tac-Toe", 3);
            int p2 = choose_opponent_type();
            std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
            players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
            if (p2 == 1) players[1] = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
            else if (p2 == 2) players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O');
            else players[1] = std::make_shared<PyramidMinimaxPlayer>("Smart AI O", 'O', board.get());
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 9) {
            auto board = std::make_shared<NumericalBoard>();
            auto ui = std::make_shared<NumericalConsoleUI>();
            std::vector<std::shared_ptr<bgf::Player<int>>> players = {
                std::make_shared<bgf::Player<int>>("Player 1", 1, bgf::PlayerType::HUMAN),
                std::make_shared<bgf::Player<int>>("Player 2", 2, bgf::PlayerType::HUMAN)
            };
            bgf::GameEngine<int>(board, players, ui).run();
        }
        else if (choice == 10) {
            auto board = std::make_shared<ObstaclesBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Obstacles Tic-Tac-Toe", 6);
            std::vector<std::shared_ptr<bgf::Player<char>>> players = {
                std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN),
                std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O')
            };
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 11) {
            auto board = std::make_shared<InfinityBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Infinity Tic-Tac-Toe", 3);
            std::vector<std::shared_ptr<bgf::Player<char>>> players = {
                std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN),
                std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O')
            };
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 12) {
            auto board = std::make_shared<UltimateBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Ultimate Tic-Tac-Toe", 9);
            std::vector<std::shared_ptr<bgf::Player<char>>> players = {
                std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN),
                std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O')
            };
            bgf::GameEngine<char>(board, players, ui).run();
        }
        else if (choice == 13) {
            auto board = std::make_shared<MemoryBoard>();
            auto ui = std::make_shared<bgf::ConsoleUI<char>>("Memory Tic-Tac-Toe", 3);
            std::vector<std::shared_ptr<bgf::Player<char>>> players = {
                std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN),
                std::make_shared<bgf::RandomPlayer<char>>("Random O", 'O')
            };
            bgf::GameEngine<char>(board, players, ui).run();
        }
    }
    return 0;
}
