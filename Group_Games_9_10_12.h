#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <iostream>
#include <optional>
#include <random>
#include <set>
#include <utility>
#include <vector>

// =========================================================
// Game #9: Numerical Tic-Tac-Toe
// =========================================================
class NumericalBoard : public bgf::Board<int> {
private:
    int moves_count = 0;
    std::set<int> used_numbers;

public:
    NumericalBoard() : bgf::Board<int>(3, 3) {
        for (auto& row : board) std::fill(row.begin(), row.end(), 0);
    }

    bool update_board(const bgf::Move<int>& move) override {
        int x = move.get_x(), y = move.get_y();
        int num = move.get_symbol();
        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != 0) return false;
        if (num < 1 || num > 9 || used_numbers.count(num)) return false;

        bool expected_odd = (moves_count % 2 == 0);
        if ((num % 2 == 1) != expected_odd) return false;

        board[x][y] = num;
        used_numbers.insert(num);
        moves_count++;
        return true;
    }

    bool is_win(int symbol) override {
        auto line15 = [](int a, int b, int c) {
            return a != 0 && b != 0 && c != 0 && (a + b + c == 15);
        };
        for (int i = 0; i < 3; ++i) {
            if (line15(board[i][0], board[i][1], board[i][2])) return true;
            if (line15(board[0][i], board[1][i], board[2][i])) return true;
        }
        return line15(board[0][0], board[1][1], board[2][2]) ||
               line15(board[0][2], board[1][1], board[2][0]);
    }

    bool is_draw(int symbol) override {
        return moves_count == 9 && !is_win(symbol);
    }

    std::vector<bgf::Move<int>> get_valid_moves(int player_parity) const override {
        std::vector<bgf::Move<int>> moves;
        bool need_odd = (moves_count % 2 == 0);
        for (int num = 1; num <= 9; ++num) {
            if (used_numbers.count(num) || ((num % 2 == 1) != need_odd)) continue;
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                    if (board[r][c] == 0) moves.emplace_back(r, c, num);
        }
        return moves;
    }
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI() : bgf::ConsoleUI<int>("Numerical Tic-Tac-Toe", 3) {}

    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override {
        int x, y, val;
        std::cout << player.get_name() << " ("
                  << (player.get_symbol() == 1 ? "Odd 1,3,5,7,9" : "Even 2,4,6,8")
                  << "), enter row col number: ";
        if (!(std::cin >> x >> y >> val)) return std::nullopt;
        return bgf::Move<int>(x, y, val);
    }
};

// =========================================================
// Game #10: Obstacles Tic-Tac-Toe
// =========================================================
class ObstaclesBoard : public bgf::Board<char> {
private:
    int moves_count = 0;
    std::mt19937 rng{std::random_device{}()};

    void add_two_obstacles() {
        std::vector<std::pair<int, int>> empty_cells;
        for (int r = 0; r < 6; ++r)
            for (int c = 0; c < 6; ++c)
                if (board[r][c] == ' ') empty_cells.push_back({r, c});

        std::shuffle(empty_cells.begin(), empty_cells.end(), rng);
        int to_place = std::min(2, static_cast<int>(empty_cells.size()));
        for (int i = 0; i < to_place; ++i)
            board[empty_cells[i].first][empty_cells[i].second] = '#';
    }

public:
    ObstaclesBoard() : bgf::Board<char>(6, 6) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (x < 0 || x >= 6 || y < 0 || y >= 6 || board[x][y] != ' ') return false;

        board[x][y] = move.get_symbol();
        moves_count++;

        if (moves_count % 2 == 0 && !is_win(move.get_symbol())) {
            add_two_obstacles();
        }
        return true;
    }

    bool is_win(char sym) override {
        const int dr[4] = {0, 1, 1, -1};
        const int dc[4] = {1, 0, 1, 1};
        for (int r = 0; r < 6; ++r) {
            for (int c = 0; c < 6; ++c) {
                if (board[r][c] != sym) continue;
                for (int d = 0; d < 4; ++d) {
                    int r3 = r + 3 * dr[d], c3 = c + 3 * dc[d];
                    if (r3 >= 0 && r3 < 6 && c3 >= 0 && c3 < 6) {
                        if (board[r + dr[d]][c + dc[d]] == sym &&
                            board[r + 2 * dr[d]][c + 2 * dc[d]] == sym &&
                            board[r3][c3] == sym)
                            return true;
                    }
                }
            }
        }
        return false;
    }

    bool is_draw(char symbol) override {
        for (int r = 0; r < 6; ++r)
            for (int c = 0; c < 6; ++c)
                if (board[r][c] == ' ') return false;
        return !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int r = 0; r < 6; ++r)
            for (int c = 0; c < 6; ++c)
                if (board[r][c] == ' ') moves.emplace_back(r, c, symbol);
        return moves;
    }
};

// =========================================================
// Game #12: Ultimate Tic-Tac-Toe
// =========================================================
class UltimateBoard : public bgf::Board<char> {
private:
    char main_grid[3][3];
    int forced_sub_r = -1;
    int forced_sub_c = -1;

    bool check_3x3_win(char g[3][3], char sym) const {
        for (int i = 0; i < 3; ++i) {
            if (g[i][0] == sym && g[i][1] == sym && g[i][2] == sym) return true;
            if (g[0][i] == sym && g[1][i] == sym && g[2][i] == sym) return true;
        }
        return (g[0][0] == sym && g[1][1] == sym && g[2][2] == sym) ||
               (g[0][2] == sym && g[1][1] == sym && g[2][0] == sym);
    }

    bool is_subgrid_full(int sr, int sc) const {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[sr * 3 + i][sc * 3 + j] == ' ') return false;
        return true;
    }

public:
    UltimateBoard() : bgf::Board<char>(9, 9) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                main_grid[i][j] = ' ';
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        char sym = move.get_symbol();
        if (x < 0 || x >= 9 || y < 0 || y >= 9 || board[x][y] != ' ') return false;

        int sr = x / 3, sc = y / 3;
        if (main_grid[sr][sc] != ' ') return false;
        if (forced_sub_r != -1 && (sr != forced_sub_r || sc != forced_sub_c)) return false;

        board[x][y] = sym;

        char sub[3][3];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                sub[i][j] = board[sr * 3 + i][sc * 3 + j];

        if (check_3x3_win(sub, sym)) {
            main_grid[sr][sc] = sym;
        } else if (is_subgrid_full(sr, sc)) {
            main_grid[sr][sc] = 'D';
        }

        int next_r = x % 3, next_c = y % 3;
        if (main_grid[next_r][next_c] == ' ' && !is_subgrid_full(next_r, next_c)) {
            forced_sub_r = next_r;
            forced_sub_c = next_c;
        } else {
            forced_sub_r = -1;
            forced_sub_c = -1;
        }
        return true;
    }

    bool is_win(char sym) override {
        return check_3x3_win(main_grid, sym);
    }

    bool is_draw(char symbol) override {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (main_grid[i][j] == ' ') return false;
        return !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int x = 0; x < 9; ++x) {
            for (int y = 0; y < 9; ++y) {
                int sr = x / 3, sc = y / 3;
                if (board[x][y] == ' ' && main_grid[sr][sc] == ' ') {
                    if (forced_sub_r == -1 || (sr == forced_sub_r && sc == forced_sub_c))
                        moves.emplace_back(x, y, symbol);
                }
            }
        }
        return moves;
    }
};