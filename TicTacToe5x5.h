#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TicTacToe5x5_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    TicTacToe5x5_Board();
    int count_three(char symbol) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class TicTacToe5x5_AIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(TicTacToe5x5_Board& sim_board, int depth, int max_depth, bool is_maximizing) const;

public:
    TicTacToe5x5_AIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class TicTacToe5x5_UI : public bgf::ConsoleUI<char> {
public:
    TicTacToe5x5_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// Call this from the main menu
void run_5x5_tictactoe();
