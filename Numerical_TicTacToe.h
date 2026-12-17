#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class NumBoard : public bgf::Board<int> {
private:
    bool used[10]{};

    bool same15(int a, int b, int c) const;

public:
    NumBoard();

    bool update_board(const bgf::Move<int>& m) override;
    bool is_win(const bgf::Player<int>& p) const override;
    bool is_draw(const bgf::Player<int>& p) const override;
};

class NumUI : public bgf::ConsoleUI<int> {
public:
    NumUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2>
        setup_players() override;

    std::optional<bgf::Move<int>>
        get_human_move(const bgf::Player<int>& p) override;
};

void start_numerical_game();
