#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

/*
- Memory Tic-Tac-Toe  (T = char)
 *
- Normal 3x3 Tic-Tac-Toe, but every placed mark is hidden on screen (shown as '#').
- The real X / O symbols stay stored in the board so win detection works as usual.
- Once the game is over the real board is revealed.
 */
class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '#';

    bool has_line(char s) const;          // does symbol s own a complete line?
    bool is_finished() const;             // someone won or the board is full

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // The only thing that makes this game "Memory": what the screen is allowed to see.
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
