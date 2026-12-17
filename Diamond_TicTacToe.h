#pragma once

#include "BoardGame_Framework.h"

class DiamondBoard : public bgf::Board<char> {
private:
    bool has_line(char symbol, int length, int direction) const;

public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondSmartPlayer : public bgf::Player<char> {
private:
    bool wins_after(const std::vector<std::vector<char>>& state, char symbol) const;
    int evaluate(const std::vector<std::vector<char>>& state, char symbol) const;

public:
    DiamondSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};
