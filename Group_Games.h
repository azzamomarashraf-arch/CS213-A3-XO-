#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <deque>
#include <vector>

// =========================================================
// Game #11: Infinity Tic-Tac-Toe
// =========================================================
class InfinityBoard : public bgf::Board<char> {
private:
    std::deque<bgf::CellPos> move_history;

public:
    InfinityBoard() : bgf::Board<char>(3, 3) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ')
            return false;

        board[x][y] = move.get_symbol();
        move_history.push_back({x, y});

        if (move_history.size() > 6) {
            bgf::CellPos oldest = move_history.front();
            move_history.pop_front();
            board[oldest.x][oldest.y] = ' ';
        }
        return true;
    }

    bool is_win(char sym) override {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) return true;
        }
        return (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
               (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
    }

    bool is_draw(char symbol) override {
        return false;
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }
};

// =========================================================
// Game #13: Memory Tic-Tac-Toe
// =========================================================
class MemoryBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

public:
    MemoryBoard() : bgf::Board<char>(3, 3) {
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

    std::vector<std::vector<char>> get_display_matrix() const override {
        std::vector<std::vector<char>> masked = board;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (masked[i][j] != ' ')
                    masked[i][j] = '?';
        return masked;
    }

    bool is_win(char sym) override {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) return true;
        }
        return (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
               (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
    }

    bool is_draw(char symbol) override {
        return (moves_count == 9) && !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }
};
