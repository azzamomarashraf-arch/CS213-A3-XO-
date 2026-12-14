#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

// =========================================================
// Game #1: SUS (3x3 Grid - Score S-U-S sequences)
// =========================================================
class SUSBoard : public bgf::Board<char> {
private:
    int moves_count = 0;
    int score_S = 0;
    int score_U = 0;

    int count_sus_through(int r, int c) const {
        int pts = 0;
        const int dr[4] = {0, 1, 1, 1};
        const int dc[4] = {1, 0, 1, -1};

        for (int d = 0; d < 4; ++d) {
            // فحص كل 3 خلايا متتالية على نفس الخط تمر بالخلية (r, c)
            for (int offset = -2; offset <= 0; ++offset) {
                int r0 = r + offset * dr[d], c0 = c + offset * dc[d];
                int r1 = r0 + dr[d],         c1 = c0 + dc[d];
                int r2 = r1 + dr[d],         c2 = c1 + dc[d];

                if (r0 >= 0 && r0 < 3 && c0 >= 0 && c0 < 3 &&
                    r2 >= 0 && r2 < 3 && c2 >= 0 && c2 < 3) {
                    if (board[r0][c0] == 'S' && board[r1][c1] == 'U' && board[r2][c2] == 'S') {
                        pts++;
                    }
                }
            }
        }
        return pts;
    }

public:
    SUSBoard() : bgf::Board<char>(3, 3) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        char sym = move.get_symbol(); // اللاعب 1 يستخدم 'S' واللاعب 2 يستخدم 'U'
        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ') return false;
        if (sym != 'S' && sym != 'U') return false;

        board[x][y] = sym;
        moves_count++;
        int gained = count_sus_through(x, y);
        if (sym == 'S') score_S += gained;
        else score_U += gained;
        return true;
    }

    bool is_win(char symbol) override {
        if (moves_count < 9) return false;
        return (symbol == 'S') ? (score_S > score_U) : (score_U > score_S);
    }

    // The game also ends when the last mover has the lower score
    bool is_lose(char symbol) override {
        if (moves_count < 9) return false;
        return (symbol == 'S') ? (score_S < score_U) : (score_U < score_S);
    }

    bool is_draw(char symbol) override {
        return (moves_count == 9) && (score_S == score_U);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<SUSBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        char sym = board[x][y];
        int lost = count_sus_through(x, y);
        if (sym == 'S') score_S -= lost;
        else score_U -= lost;
        board[x][y] = ' ';
        moves_count--;
    }

    int get_score_diff(char sym) const {
        return (sym == 'S') ? (score_S - score_U) : (score_U - score_S);
    }
    bool is_full() const { return moves_count == 9; }
};

// Smart AI for #1 SUS (Minimax)
class SUSMinimaxPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int minimax(SUSBoard& sim, bool is_max) {
        if (sim.is_full()) return sim.get_score_diff(symbol) * 10;

        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);
        int best = is_max ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

        for (const auto& m : moves) {
            sim.update_board(m);
            int val = minimax(sim, !is_max);
            sim.undo_move(m);
            best = is_max ? std::max(best, val) : std::min(best, val);
        }
        return best;
    }

public:
    SUSMinimaxPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'S') ? 'U' : 'S';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<SUSBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = minimax(*sim, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};

// =========================================================
// Game #2: Four-in-a-row (6x7 Grid - Gravity drop)
// =========================================================
class FourInARowBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

public:
    FourInARowBoard() : bgf::Board<char>(6, 7) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    // اللاعب يختار العمود y (ويمكن تجاهل x أو إدخاله 0) فتسقط القطعة في أدنى صف فارغ
    bool update_board(const bgf::Move<char>& move) override {
        int col = move.get_y();
        if (col < 0 || col >= 7) return false;

        for (int row = 5; row >= 0; --row) {
            if (board[row][col] == ' ') {
                board[row][col] = move.get_symbol();
                moves_count++;
                return true;
            }
        }
        return false; // العمود ممتلئ
    }

    bool is_win(char sym) override {
        const int dr[4] = {0, 1, 1, -1};
        const int dc[4] = {1, 0, 1, 1};

        for (int r = 0; r < 6; ++r) {
            for (int c = 0; c < 7; ++c) {
                if (board[r][c] != sym) continue;
                for (int d = 0; d < 4; ++d) {
                    int r3 = r + 3 * dr[d], c3 = c + 3 * dc[d];
                    if (r3 >= 0 && r3 < 6 && c3 >= 0 && c3 < 7) {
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
        return moves_count == 42 && !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        // ترتيب الأعمدة من المنتصف للأطراف لتحسين أداء Alpha-Beta Pruning
        const int order[7] = {3, 2, 4, 1, 5, 0, 6};
        for (int col : order) {
            for (int row = 5; row >= 0; --row) {
                if (board[row][col] == ' ') {
                    moves.emplace_back(row, col, symbol);
                    break;
                }
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<FourInARowBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        int col = move.get_y();
        for (int row = 0; row < 6; ++row) {
            if (board[row][col] != ' ') {
                board[row][col] = ' ';
                moves_count--;
                break;
            }
        }
    }

    int evaluate(char ai_sym, char opp_sym) const {
        int score = 0;
        for (int r = 0; r < 6; ++r)
            if (board[r][3] == ai_sym) score += 3; // أفضلية العمود الأوسط
        return score;
    }
};

// Smart AI for #2 Four-in-a-row (Depth-Limited Minimax + Alpha-Beta)
class FourInARowAIPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int alphabeta(FourInARowBoard& sim, int depth, int alpha, int beta, bool is_max) {
        if (sim.is_win(symbol)) return 1000 + depth;
        if (sim.is_win(opp_sym)) return -1000 - depth;
        if (sim.is_draw(symbol) || depth == 0) return sim.evaluate(symbol, opp_sym);

        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);

        if (is_max) {
            int val = std::numeric_limits<int>::min();
            for (const auto& m : moves) {
                sim.update_board(m);
                val = std::max(val, alphabeta(sim, depth - 1, alpha, beta, false));
                sim.undo_move(m);
                alpha = std::max(alpha, val);
                if (alpha >= beta) break;
            }
            return val;
        } else {
            int val = std::numeric_limits<int>::max();
            for (const auto& m : moves) {
                sim.update_board(m);
                val = std::min(val, alphabeta(sim, depth - 1, alpha, beta, true));
                sim.undo_move(m);
                beta = std::min(beta, val);
                if (alpha >= beta) break;
            }
            return val;
        }
    }

public:
    FourInARowAIPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<FourInARowBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = alphabeta(*sim, 5, -100000, 100000, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};

// =========================================================
// Game #3: 5x5 Tic-Tac-Toe (24 moves - Most 3-in-a-row wins)
// =========================================================
class FiveByFiveBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

public:
    FiveByFiveBoard() : bgf::Board<char>(5, 5) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    int count_three_in_a_row(char sym) const {
        int count = 0;
        const int dr[4] = {0, 1, 1, 1};
        const int dc[4] = {1, 0, 1, -1};

        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (board[r][c] != sym) continue;
                for (int d = 0; d < 4; ++d) {
                    int r2 = r + 2 * dr[d], c2 = c + 2 * dc[d];
                    if (r2 >= 0 && r2 < 5 && c2 >= 0 && c2 < 5) {
                        if (board[r + dr[d]][c + dc[d]] == sym && board[r2][c2] == sym)
                            count++;
                    }
                }
            }
        }
        return count;
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (x < 0 || x >= 5 || y < 0 || y >= 5 || board[x][y] != ' ' || moves_count >= 24)
            return false;
        board[x][y] = move.get_symbol();
        moves_count++;
        return true;
    }

    bool is_win(char symbol) override {
        if (moves_count < 24) return false;
        char opp = (symbol == 'X') ? 'O' : 'X';
        return count_three_in_a_row(symbol) > count_three_in_a_row(opp);
    }

    // The game also ends when the last mover has fewer lines
    bool is_lose(char symbol) override {
        if (moves_count < 24) return false;
        char opp = (symbol == 'X') ? 'O' : 'X';
        return count_three_in_a_row(symbol) < count_three_in_a_row(opp);
    }

    bool is_draw(char symbol) override {
        if (moves_count < 24) return false;
        return count_three_in_a_row('X') == count_three_in_a_row('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        if (moves_count >= 24) return moves;
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<FiveByFiveBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        board[move.get_x()][move.get_y()] = ' ';
        moves_count--;
    }

    int get_moves_count() const { return moves_count; }
};

// Smart AI for #3 5x5 Tic-Tac-Toe
class FiveByFiveAIPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int minimax(FiveByFiveBoard& sim, int depth, int alpha, int beta, bool is_max) {
        if (sim.get_moves_count() == 24 || depth == 0) {
            return (sim.count_three_in_a_row(symbol) - sim.count_three_in_a_row(opp_sym)) * 10;
        }
        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);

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
    FiveByFiveAIPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<FiveByFiveBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = minimax(*sim, 3, -10000, 10000, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};

// =========================================================
// Game #4: Word Tic-Tac-Toe (3x3 Grid + dic.txt)
// =========================================================
class WordBoard : public bgf::Board<char> {
private:
    int moves_count = 0;
    std::unordered_set<std::string> dictionary;

    bool check_word(char a, char b, char c) const {
        if (a == ' ' || b == ' ' || c == ' ') return false;
        std::string w = {a, b, c};
        std::string rev = {c, b, a};
        return dictionary.count(w) > 0 || dictionary.count(rev) > 0;
    }

public:
    WordBoard(const std::string& dict_path = "dic.txt") : bgf::Board<char>(3, 3) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
        std::ifstream file(dict_path);
        std::string word;
        while (file >> word) {
            if (word.size() == 3) {
                for (char& ch : word) ch = static_cast<char>(std::toupper(ch));
                dictionary.insert(word);
            }
        }
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        char letter = static_cast<char>(std::toupper(move.get_symbol()));
        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ' || !std::isalpha(letter))
            return false;
        board[x][y] = letter;
        moves_count++;
        return true;
    }

    bool is_win(char symbol) override {
        for (int i = 0; i < 3; ++i) {
            if (check_word(board[i][0], board[i][1], board[i][2])) return true;
            if (check_word(board[0][i], board[1][i], board[2][i])) return true;
        }
        return check_word(board[0][0], board[1][1], board[2][2]) ||
               check_word(board[0][2], board[1][1], board[2][0]);
    }

    bool is_draw(char symbol) override {
        return moves_count == 9 && !is_win(symbol);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ')
                    for (char ch = 'A'; ch <= 'Z'; ++ch)
                        moves.emplace_back(i, j, ch);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<WordBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        board[move.get_x()][move.get_y()] = ' ';
        moves_count--;
    }
};

// واجهة إدخال مخصصة للعبة الكلمات لقراءة الإحداثيات والحرف
class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI() : bgf::ConsoleUI<char>("Word Tic-Tac-Toe", 3) {}

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        char letter;
        std::cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
        if (!(std::cin >> x >> y >> letter)) return std::nullopt;
        return bgf::Move<char>(x, y, static_cast<char>(std::toupper(letter)));
    }
};

// Smart AI for #4 Word Tic-Tac-Toe (Searches immediate win or safe letter)
class WordAIPlayer : public bgf::Player<char> {
public:
    WordAIPlayer(std::string name, bgf::Board<char>* b)
        : bgf::Player<char>(name, 'A', bgf::PlayerType::AI) {
        this->boardPtr = b;
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<WordBoard*>(cloned.get());
        auto all_moves = sim->get_valid_moves('A');
        if (all_moves.empty()) return std::nullopt;

        // 1. البحث عن حركة تكمل كلمة صحيحة فوراً
        for (const auto& m : all_moves) {
            sim->update_board(m);
            bool won = sim->is_win(m.get_symbol());
            sim->undo_move(m);
            if (won) return m;
        }

        // 2. اختيار حرف لا يترك للخصم فرصة فوز فورية في الحركة التالية
        for (const auto& m : all_moves) {
            sim->update_board(m);
            bool opp_can_win = false;
            for (const auto& reply : sim->get_valid_moves('A')) {
                sim->update_board(reply);
                if (sim->is_win(reply.get_symbol())) { opp_can_win = true; sim->undo_move(reply); break; }
                sim->undo_move(reply);
            }
            sim->undo_move(m);
            if (!opp_can_win) return m;
        }
        return all_moves[0];
    }
};

// =========================================================
// Game #6: Diamond Tic-Tac-Toe (5x5 Grid - Line of 3 + Line of 4)
// =========================================================
class DiamondBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

    struct Line {
        int dir;
        std::set<std::pair<int, int>> cells;
    };

    std::vector<Line> find_lines(char sym, int len) const {
        std::vector<Line> result;
        const int dr[4] = {0, 1, 1, 1};
        const int dc[4] = {1, 0, 1, -1};

        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                for (int d = 0; d < 4; ++d) {
                    int end_r = r + (len - 1) * dr[d];
                    int end_c = c + (len - 1) * dc[d];
                    if (end_r < 0 || end_r >= 5 || end_c < 0 || end_c >= 5) continue;

                    bool ok = true;
                    std::set<std::pair<int, int>> cells;
                    for (int k = 0; k < len; ++k) {
                        int nr = r + k * dr[d], nc = c + k * dc[d];
                        if (board[nr][nc] != sym) { ok = false; break; }
                        cells.insert({nr, nc});
                    }
                    if (ok) result.push_back({d, cells});
                }
            }
        }
        return result;
    }

public:
    DiamondBoard() : bgf::Board<char>(5, 5) {
        for (auto& row : board) std::fill(row.begin(), row.end(), ' ');
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (x < 0 || x >= 5 || y < 0 || y >= 5 || board[x][y] != ' ') return false;
        board[x][y] = move.get_symbol();
        moves_count++;
        return true;
    }

    // الفوز يتطلب وجود خط من 3 وخط من 4 في اتجاهين مختلفين ويتقاطعان في خلية واحدة على الأكثر
    bool is_win(char sym) override {
        auto lines3 = find_lines(sym, 3);
        auto lines4 = find_lines(sym, 4);

        for (const auto& l3 : lines3) {
            for (const auto& l4 : lines4) {
                if (l3.dir == l4.dir) continue;
                int shared = 0;
                for (const auto& cell : l3.cells)
                    if (l4.cells.count(cell)) shared++;
                if (shared <= 1) return true;
            }
        }
        return false;
    }

    bool is_draw(char symbol) override {
        return moves_count == 25 && !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<DiamondBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        board[move.get_x()][move.get_y()] = ' ';
        moves_count--;
    }

    int heuristic(char sym) const {
        return static_cast<int>(find_lines(sym, 3).size()) * 15 +
               static_cast<int>(find_lines(sym, 4).size()) * 40;
    }
};

// Smart AI for #6 Diamond Tic-Tac-Toe
class DiamondAIPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int minimax(DiamondBoard& sim, int depth, int alpha, int beta, bool is_max) {
        if (sim.is_win(symbol)) return 1000 + depth;
        if (sim.is_win(opp_sym)) return -1000 - depth;
        if (sim.is_draw(symbol) || depth == 0)
            return sim.heuristic(symbol) - sim.heuristic(opp_sym);

        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);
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
    DiamondAIPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<DiamondBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = minimax(*sim, 3, -10000, 10000, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};

// =========================================================
// Game #8: Pyramid Tic-Tac-Toe (3 rows, 9 valid cells)
// =========================================================
class PyramidBoard : public bgf::Board<char> {
private:
    int moves_count = 0;

    bool is_valid_pyramid_cell(int r, int c) const {
        if (r == 0) return c == 2;
        if (r == 1) return c >= 1 && c <= 3;
        if (r == 2) return c >= 0 && c <= 4;
        return false;
    }

public:
    PyramidBoard() : bgf::Board<char>(3, 5) {
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 5; ++c)
                board[r][c] = is_valid_pyramid_cell(r, c) ? ' ' : '#';
    }

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x(), y = move.get_y();
        if (!is_valid_pyramid_cell(x, y) || board[x][y] != ' ') return false;
        board[x][y] = move.get_symbol();
        moves_count++;
        return true;
    }

    bool is_win(char sym) override {
        // العمود الأوسط
        if (board[0][2] == sym && board[1][2] == sym && board[2][2] == sym) return true;
        // الصف الأوسط
        if (board[1][1] == sym && board[1][2] == sym && board[1][3] == sym) return true;
        // صف القاعدة (أي 3 خلايا متجاورة)
        for (int c = 0; c <= 2; ++c)
            if (board[2][c] == sym && board[2][c + 1] == sym && board[2][c + 2] == sym) return true;
        // القطران
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
        if (board[0][2] == sym && board[1][3] == sym && board[2][4] == sym) return true;
        return false;
    }

    bool is_draw(char symbol) override {
        return moves_count == 9 && !is_win('X') && !is_win('O');
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 5; ++c)
                if (board[r][c] == ' ') moves.emplace_back(r, c, symbol);
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        return std::make_unique<PyramidBoard>(*this);
    }

    void undo_move(const bgf::Move<char>& move) override {
        board[move.get_x()][move.get_y()] = ' ';
        moves_count--;
    }
};

// Smart AI for #8 Pyramid Tic-Tac-Toe (Full Minimax)
class PyramidMinimaxPlayer : public bgf::Player<char> {
private:
    char opp_sym;

    int minimax(PyramidBoard& sim, bool is_max) {
        if (sim.is_win(symbol)) return 10;
        if (sim.is_win(opp_sym)) return -10;
        if (sim.is_draw(symbol)) return 0;

        char cur = is_max ? symbol : opp_sym;
        auto moves = sim.get_valid_moves(cur);
        int best = is_max ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

        for (const auto& m : moves) {
            sim.update_board(m);
            int val = minimax(sim, !is_max);
            sim.undo_move(m);
            best = is_max ? std::max(best, val) : std::min(best, val);
        }
        return best;
    }

public:
    PyramidMinimaxPlayer(std::string name, char sym, bgf::Board<char>* b)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {
        this->boardPtr = b;
        opp_sym = (sym == 'X') ? 'O' : 'X';
    }

    std::optional<bgf::Move<char>> choose_move() override {
        auto cloned = boardPtr->clone();
        auto* sim = dynamic_cast<PyramidBoard*>(cloned.get());
        auto moves = sim->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_val = std::numeric_limits<int>::min();
        bgf::Move<char> best_move = moves[0];
        for (const auto& m : moves) {
            sim->update_board(m);
            int val = minimax(*sim, false);
            sim->undo_move(m);
            if (val > best_val) { best_val = val; best_move = m; }
        }
        return best_move;
    }
};
