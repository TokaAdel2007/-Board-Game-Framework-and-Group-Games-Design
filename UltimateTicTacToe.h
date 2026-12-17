#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <optional>
#include <string>

class UltimateTicTacToe_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char DRAW_MARK = 'D';

    std::array<std::array<char, 3>, 3> main_grid; 
    int next_sub_r = -1; 
    int next_sub_c = -1;

    bool check_3x3_win(char sym, int start_r, int start_c) const;
    bool is_subboard_full(int sub_r, int sub_c) const;
    bool check_main_win(char sym) const;
    bool is_main_full() const;

public:
    UltimateTicTacToe_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_next_sub_r() const { return next_sub_r; }
    int get_next_sub_c() const { return next_sub_c; }
    const std::array<std::array<char, 3>, 3>& get_main_grid() const { return main_grid; }
};

class UltimateTicTacToe_UI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<UltimateTicTacToe_Board> ult_board;

public:
    explicit UltimateTicTacToe_UI(std::shared_ptr<UltimateTicTacToe_Board> board_ptr);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_ultimate_tictactoe();