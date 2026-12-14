#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard() : bgf::Board<char>(4, 4) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');

        board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
        board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
    }

    bool update_board(const bgf::Move<char>& move) override {
        if (!move.has_origin()) return false;
        bgf::CellPos from = move.get_origin();
        int to_x = move.get_x();
        int to_y = move.get_y();
        char sym = move.get_symbol();

        if (from.x < 0 || from.x >= 4 || from.y < 0 || from.y >= 4) return false;
        if (to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) return false;
        if (board[from.x][from.y] != sym || board[to_x][to_y] != ' ') return false;

        int dist = std::abs(from.x - to_x) + std::abs(from.y - to_y);
        if (dist != 1) return false;

        board[from.x][from.y] = ' ';
        board[to_x][to_y] = sym;
        return true;
    }

    bool is_win(char sym) override {
        const int dx[4] = {0, 1, 1, 1};
        const int dy[4] = {1, 0, 1, -1};

        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (board[r][c] != sym) continue;
                for (int d = 0; d < 4; ++d) {
                    int r2 = r + dx[d], c2 = c + dy[d];
                    int r3 = r + 2 * dx[d], c3 = c + 2 * dy[d];
                    if (r3 >= 0 && r3 < 4 && c3 >= 0 && c3 < 4) {
                        if (board[r2][c2] == sym && board[r3][c3] == sym)
                            return true;
                    }
                }
            }
        }
        return false;
    }

    bool is_draw(char symbol) override {
        return get_valid_moves(symbol).empty();
    }

    std::vector<bgf::Move<char>> get_valid_moves(char sym) const override {
        std::vector<bgf::Move<char>> moves;
        const int dx[4] = {-1, 1, 0, 0};
        const int dy[4] = {0, 0, -1, 1};

        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (board[r][c] != sym) continue;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dx[d], nc = c + dy[d];
                    if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4 && board[nr][nc] == ' ') {
                        moves.emplace_back(nr, nc, sym, bgf::CellPos{r, c});
                    }
                }
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<FourByFourBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        if (!move.has_origin()) return;
        bgf::CellPos from = move.get_origin();
        board[from.x][from.y] = move.get_symbol();
        board[move.get_x()][move.get_y()] = ' ';
    }

    int evaluate(char ai_sym) const {
        int score = 0;
        for (int r = 1; r <= 2; ++r)
            for (int c = 1; c <= 2; ++c)
                if (board[r][c] == ai_sym) score += 5;
        return score;
    }
};

class FourByFourAIPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int minimax(FourByFourBoard& sim, int depth, int alpha, int beta, bool is_max) {
        if (sim.is_win(symbol)) return 1000 + depth;
        if (sim.is_win(opp_sym)) return -1000 - depth;
        if (depth == 0) return sim.evaluate(symbol) - sim.evaluate(opp_sym);

        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);
        if (moves.empty()) return 0;

        if (is_max) {
            int val = std::numeric_limits<int>::min();
            for (const auto& m : moves) {
                sim.update_board(m);
                val = std::max(val, minimax(sim, depth - 1, alpha, beta, false));
                sim.undo_move(m);
                alpha = std::max(alpha, val);
                if (alpha >= beta) break;
            }
            return val;
        } else {
            int val = std::numeric_limits<int>::max();
            for (const auto& m : moves) {
                sim.update_board(m);
                val = std::min(val, minimax(sim, depth - 1, alpha, beta, true));
                sim.undo_move(m);
                beta = std::min(beta, val);
                if (alpha >= beta) break;
            }
            return val;
        }
    }

public:
    FourByFourAIPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<FourByFourBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = minimax(*sim, 4, -10000, 10000, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI() : bgf::ConsoleUI<char>("4x4 Tic-Tac-Toe", 4) {}

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int from_x, from_y, to_x, to_y;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter piece row col and target row col (0-3): ";
        if (!(std::cin >> from_x >> from_y >> to_x >> to_y)) return std::nullopt;
        return bgf::Move<char>(to_x, to_y, player.get_symbol(), bgf::CellPos{from_x, from_y});
    }
};