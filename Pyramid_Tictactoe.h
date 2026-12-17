#pragma once
#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

// Board is stored in a 3x5 grid:
//        . . T . .        T = top (1 cell)
//        . M M M .        M = middle row (3 cells)
//        B B B B B        B = base (5 cells)
// '#' = not part of the pyramid, '_' = empty cell
class PyramidBoard : public Board<char> {
public:
    PyramidBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;

    bool has_three(char s) const;
};

// ================= Smart AI (Minimax) =================
class Pyramid_AIPlayer : public Player<char> {
    int minimax(PyramidBoard& sim, int depth, bool maximizing);
public:
    Pyramid_AIPlayer(std::string name, char symbol);
    std::optional<Move<char>> choose_move() override;
};

// ================= Console UI =================
class Pyramid_UI : public ConsoleUI<char> {
public:
    Pyramid_UI();
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};

void run_Pyramid_game();
