#include "Numerical_TicTacToe.h"

#include <iostream>
#include <limits>
#include <string>

bool NumBoard::same15(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && a + b + c == 15;
}

NumBoard::NumBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumBoard::update_board(const bgf::Move<int>& m) {
    int r = m.get_x();
    int c = m.get_y();
    int val = m.get_symbol();

    if (!in_bounds(r, c) || val < 1 || val > 9)
        return false;

    if (board[r][c] != 0 || used[val])
        return false;

    if (n_moves % 2 == 0 && val % 2 == 0)
        return false;

    if (n_moves % 2 == 1 && val % 2 == 1)
        return false;

    board[r][c] = val;
    used[val] = true;
    n_moves++;

    return true;
}

bool NumBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; i++) {
        if (same15(board[i][0], board[i][1], board[i][2]))
            return true;

        if (same15(board[0][i], board[1][i], board[2][i]))
            return true;
    }

    return same15(board[0][0], board[1][1], board[2][2]) ||
           same15(board[0][2], board[1][1], board[2][0]);
}

bool NumBoard::is_draw(const bgf::Player<int>& p) const {
    return !is_win(p) && n_moves == 9;
}

NumUI::NumUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumUI::setup_players() {
    std::string p1, p2;

    std::cout << "Player 1 name: ";
    std::cin >> p1;

    std::cout << "Player 2 name: ";
    std::cin >> p2;

    return {
        std::make_shared<bgf::Player<int>>(p1, 1, bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<int>>(p2, 2, bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<int>>
NumUI::get_human_move(const bgf::Player<int>& p) {
    int r, c, val;

    std::cout << p.get_name() << " (row col num): ";

    if (!(std::cin >> r >> c >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<int>(r, c, val);
}

void start_numerical_game() {
    auto b = std::make_shared<NumBoard>();
    auto ui = std::make_shared<NumUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(b, players, ui);
    engine.run();
}
