#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class MisereBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

    bool has_three_in_a_row(char sym) const {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) return true;
        }
        if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) return true;
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
        return false;
    }

public:
    MisereBoard() : bgf::Board<char>(3, 3) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ')
            return false;
        board[x][y] = move.get_symbol();
        moves_count++;
        return true;
    }

    bool is_win(char symbol) override {
        return false;
    }

    bool is_lose(char symbol) override {
        return has_three_in_a_row(symbol);
    }

    bool is_draw(char symbol) override {
        return (moves_count == 9) && !has_three_in_a_row('X') && !has_three_in_a_row('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<MisereBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        board[move.get_x()][move.get_y()] = ' ';
        moves_count--;
    }
};

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol;

    int minimax(MisereBoard& sim_board, bool is_maximizing) {
        if (sim_board.is_lose(symbol)) return -10;
        if (sim_board.is_lose(opponent_symbol)) return 10;
        if (sim_board.is_draw(symbol)) return 0;

        char current_sym = is_maximizing ? symbol : opponent_symbol;
        auto moves = sim_board.get_valid_moves(current_sym);

        if (is_maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& m : moves) {
                sim_board.update_board(m);
                best = std::max(best, minimax(sim_board, false));
                sim_board.undo_move(m);
            }
            return best;
        } else {
            int best = std::numeric_limits<int>::max();
            for (const auto& m : moves) {
                sim_board.update_board(m);
                best = std::min(best, minimax(sim_board, true));
                sim_board.undo_move(m);
            }
            return best;
        }
    }

public:
    MisereMinimaxPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opponent_symbol = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned_base = boardPtr->clone();
        auto* sim_board = dynamic_cast<MisereBoard*>(cloned_base.get());
        auto moves = sim_board->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];

        for (const auto& m : moves) {
            sim_board->update_board(m);
            int move_val = minimax(*sim_board, false);
            sim_board->undo_move(m);
            if (move_val > best_val) {
                best_val = move_val;
                best_move = m;
            }
        }
        return best_move;
    }
};