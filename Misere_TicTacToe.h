#pragma once

#include "BoardGame_Framework.h"

class MisereBoard : public bgf::Board<char> {
private:
    bool has_three(char symbol) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MisereSmartPlayer : public bgf::Player<char> {
private:
    int minimax(std::vector<std::vector<char>>& state, char turn, char aiSymbol) const;

public:
    MisereSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
