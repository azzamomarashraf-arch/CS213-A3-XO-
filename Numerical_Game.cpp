#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <set>

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

int NumericalBoard::owner_of(int number) {
    return (number % 2 == 1) ? 1 : 2;
}

int NumericalBoard::next_owner() const {
    return (this->n_moves % 2 == 0) ? 1 : 2;
}

int NumericalBoard::last_owner() const {
    return (this->n_moves % 2 == 1) ? 1 : 2;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!this->in_bounds(x, y) || this->board[x][y] != BLANK) return false;
    if (number < 1 || number > 9 || used[number]) return false;
    if (owner_of(number) != next_owner()) return false;

    this->board[x][y] = number;
    used[number] = true;
    ++this->n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!this->in_bounds(x, y) || this->board[x][y] == BLANK || this->board[x][y] != move.get_symbol()) return false;

    used[this->board[x][y]] = false;
    this->board[x][y] = BLANK;
    --this->n_moves;
    return true;
}

bool NumericalBoard::has_sum15_line() const {
    auto line_ok = [](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
        };

    for (int i = 0; i < 3; ++i) {
        if (line_ok(this->board[i][0], this->board[i][1], this->board[i][2])) return true;
        if (line_ok(this->board[0][i], this->board[1][i], this->board[2][i])) return true;
    }
    return line_ok(this->board[0][0], this->board[1][1], this->board[2][2]) ||
        line_ok(this->board[0][2], this->board[1][1], this->board[2][0]);
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    return this->n_moves > 0 && player.get_symbol() == last_owner() && has_sum15_line();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return this->n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    for (int number = 1; number <= 9; ++number) {
        if (used[number] || owner_of(number) != symbol) continue;

        for (int i = 0; i < this->rows; ++i) {
            for (int j = 0; j < this->columns; ++j) {
                if (this->board[i][j] == BLANK) {
                    moves.emplace_back(i, j, number);
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    std::string separator = "    " + std::string(4 * cols + 1, '-');

    std::cout << "\n     ";
    for (int j = 0; j < cols; ++j) std::cout << " " << j << "  ";
    std::cout << "\n" << separator << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << "  " << i << " |";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == 0) std::cout << " . |";
            else                   std::cout << " " << matrix[i][j] << " |";
        }
        std::cout << "\n" << separator << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int id) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, id);
        case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available for this game yet. Using Random computer.\n";
            return std::make_shared<bgf::RandomPlayer<int>>(name, id);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, id, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    std::set<int> available;
    if (const bgf::Board<int>* b = player.get_board_ptr()) {
        for (const auto& m : b->get_valid_moves(player.get_symbol())) {
            available.insert(m.get_symbol());
        }
    }

    std::cout << "\n" << player.get_name() << ", your numbers:";
    for (int n : available) std::cout << " " << n;
    std::cout << "\nEnter row, column and number: ";

    int x, y, number;
    while (!(std::cin >> x >> y >> number)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "Invalid input. Enter three numbers (row column number): ";
    }

    return bgf::Move<int>(x, y, number);
}