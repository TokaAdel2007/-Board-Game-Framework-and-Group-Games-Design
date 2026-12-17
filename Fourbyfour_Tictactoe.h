#pragma once
#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

// ================= Board =================
class FourByFourBoard : public Board<char> {
public:
    static const int MAX_MOVES = 80;   // after this many moves the game is a draw

    FourByFourBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    bool has_three(char s) const;      // 3 in a row/column/diagonal
    int  potential(char s) const;      // heuristic used by the AI
};

// ================= Smart AI (Minimax + Alpha-Beta) =================
class FourByFour_AIPlayer : public Player<char> {
    int minimax(FourByFourBoard& sim, int depth, int alpha, int beta, bool maximizing);
public:
    FourByFour_AIPlayer(std::string name, char symbol);
    std::optional<Move<char>> choose_move() override;
};

// ================= Console UI =================
class FourByFour_UI : public ConsoleUI<char> {
public:
    FourByFour_UI();
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};

// Call this from a main (or later from the menu)
void run_FourByFour_game();