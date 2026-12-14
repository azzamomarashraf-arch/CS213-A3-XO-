#pragma once
#include <iostream>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace bgf {

struct CellPos {
    int x;
    int y;
};

enum class PlayerType {
    HUMAN,
    RANDOM,
    AI
};

enum class GameStatus {
    IN_PROGRESS,
    WIN,
    LOSE,
    DRAW
};

template <typename T>
class Move {
private:
    int x;
    int y;
    T symbol;
    std::optional<CellPos> origin;

public:
    Move(int x, int y, T symbol, std::optional<CellPos> origin = std::nullopt)
        : x(x), y(y), symbol(symbol), origin(origin) {}

    int get_x() const { return x; }
    int get_y() const { return y; }
    T get_symbol() const { return symbol; }
    bool has_origin() const { return origin.has_value(); }
    CellPos get_origin() const { return *origin; }
};

template <typename T>
class Board {
protected:
    int rows;
    int cols;
    std::vector<std::vector<T>> board;

public:
    Board(int r, int c) : rows(r), cols(c), board(r, std::vector<T>(c)) {}
    virtual ~Board() = default;

    virtual bool update_board(const Move<T>& move) = 0;
    virtual bool is_win(T symbol) = 0;
    virtual bool is_draw(T symbol) = 0;

    virtual bool is_lose(T symbol) { return false; }
    virtual std::vector<Move<T>> get_valid_moves(T symbol) const { return {}; }
    virtual std::unique_ptr<Board<T>> clone() const { return nullptr; }
    virtual void undo_move(const Move<T>& move) {}
    virtual std::vector<std::vector<T>> get_display_matrix() const { return board; }

    int get_rows() const { return rows; }
    int get_cols() const { return cols; }
};

template <typename T>
class Player {
protected:
    std::string name;
    T symbol;
    PlayerType type;
    Board<T>* boardPtr = nullptr;

public:
    Player(std::string n, T s, PlayerType t)
        : name(std::move(n)), symbol(s), type(t) {}
    virtual ~Player() = default;

    std::string get_name() const { return name; }
    T get_symbol() const { return symbol; }
    PlayerType get_type() const { return type; }
    void set_board_ptr(Board<T>* b) { boardPtr = b; }

    virtual std::optional<Move<T>> choose_move() { return std::nullopt; }
};

template <typename T>
class RandomPlayer : public Player<T> {
private:
    mutable std::mt19937 rng{std::random_device{}()};

public:
    RandomPlayer(std::string n, T s)
        : Player<T>(std::move(n), s, PlayerType::RANDOM) {}

    std::optional<Move<T>> choose_move() override {
        if (!this->boardPtr) return std::nullopt;
        auto moves = this->boardPtr->get_valid_moves(this->symbol);
        if (moves.empty()) return std::nullopt;
        std::uniform_int_distribution<size_t> dist(0, moves.size() - 1);
        return moves[dist(rng)];
    }
};

template <typename T>
class UI {
public:
    virtual ~UI() = default;
    virtual void display_board_matrix(const std::vector<std::vector<T>>& matrix) const = 0;
    virtual void display_message(const std::string& msg) const = 0;
    virtual std::optional<Move<T>> get_human_move(const Player<T>& player) = 0;
};

template <typename T>
class ConsoleUI : public UI<T> {
protected:
    std::string title;
    int grid_size;

public:
    ConsoleUI(std::string t, int n = 3) : title(std::move(t)), grid_size(n) {}

    void display_board_matrix(const std::vector<std::vector<T>>& matrix) const override {
        if (matrix.empty()) return;
        int r_cnt = static_cast<int>(matrix.size());
        int c_cnt = static_cast<int>(matrix[0].size());

        std::cout << "\n--- " << title << " ---\n   ";
        for (int c = 0; c < c_cnt; ++c) std::cout << " " << c << "  ";
        std::cout << "\n";

        for (int r = 0; r < r_cnt; ++r) {
            std::cout << r << " |";
            for (int c = 0; c < c_cnt; ++c) {
                std::cout << " " << matrix[r][c] << " |";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    void display_message(const std::string& msg) const override {
        std::cout << msg << "\n";
    }

    std::optional<Move<T>> get_human_move(const Player<T>& player) override {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col: ";
        if (!(std::cin >> x >> y)) return std::nullopt;
        return Move<T>(x, y, player.get_symbol());
    }
};

template <typename T>
class GameEngine final {
private:
    std::shared_ptr<Board<T>> boardPtr;
    std::vector<std::shared_ptr<Player<T>>> players;
    std::shared_ptr<UI<T>> ui;
    size_t current_turn = 0;
    GameStatus status = GameStatus::IN_PROGRESS;
    std::string status_message;

public:
    GameEngine(std::shared_ptr<Board<T>> b,
               std::vector<std::shared_ptr<Player<T>>> p,
               std::shared_ptr<UI<T>> u)
        : boardPtr(std::move(b)), players(std::move(p)), ui(std::move(u)) {
        for (auto& pl : players) {
            if (pl) pl->set_board_ptr(boardPtr.get());
        }
    }

    bool submit_move(const Move<T>& move) {
        if (status != GameStatus::IN_PROGRESS) return false;
        if (!boardPtr->update_board(move)) return false;

        Player<T>& active = *players[current_turn];
        T sym = active.get_symbol();

        if (boardPtr->is_win(sym)) {
            status = GameStatus::WIN;
            status_message = active.get_name() + " wins!";
        } else if (boardPtr->is_lose(sym)) {
            status = GameStatus::LOSE;
            size_t other = (current_turn + 1) % players.size();
            status_message = active.get_name() + " loses! " + players[other]->get_name() + " wins!";
        } else if (boardPtr->is_draw(sym)) {
            status = GameStatus::DRAW;
            status_message = "Game ended in a draw!";
        } else {
            current_turn = (current_turn + 1) % players.size();
        }
        return true;
    }

    void step_ai() {
        if (status != GameStatus::IN_PROGRESS) return;
        Player<T>& active = *players[current_turn];
        if (active.get_type() != PlayerType::HUMAN) {
            auto move = active.choose_move();
            if (move) submit_move(*move);
        }
    }

    void run() {
        ui->display_board_matrix(boardPtr->get_display_matrix());
        while (status == GameStatus::IN_PROGRESS) {
            Player<T>& active = *players[current_turn];
            auto fetch_move = [&]() -> std::optional<Move<T>> {
                return (active.get_type() == PlayerType::HUMAN)
                           ? ui->get_human_move(active)
                           : active.choose_move();
            };
            std::optional<Move<T>> move = fetch_move();
            while (!move || !submit_move(*move)) {
                if (!std::cin) return;
                ui->display_message("Invalid move. Try again.");
                move = fetch_move();
            }
            ui->display_board_matrix(boardPtr->get_display_matrix());
        }
        ui->display_message(status_message);
    }

    GameStatus get_status() const { return status; }
    std::string get_status_message() const { return status_message; }
};

} // namespace bgf