#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

/*
 * Numerical Tic-Tac-Toe  (T = int)
 *
 * Player 1 (symbol 1) plays the odd numbers  1,3,5,7,9
 * Player 2 (symbol 2) plays the even numbers 2,4,6,8
 * A player wins by completing ANY line (row/col/diagonal) whose three numbers sum to 15.
 *
 * Design note: Player<int>::symbol is NOT the number placed. It is just the player's id
 * (1 = odd player, 2 = even player). The number placed travels inside Move<int>::symbol.
 */
class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    std::array<bool, 10> used{};          // used[n] == true once number n is on the board

    static int owner_of(int number);      // 1 for odd numbers, 2 for even numbers
    int next_owner() const;               // whose turn it is (derived from n_moves)
    int last_owner() const;               // who made the most recent move
    bool has_sum15_line() const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
