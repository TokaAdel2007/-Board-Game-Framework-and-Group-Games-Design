#include "UltimateTicTacToe.h"
#include <iostream>
#include <limits>
#include <cctype>

// ==================== UltimateTicTacToe_Board ====================

UltimateTicTacToe_Board::UltimateTicTacToe_Board()
    : bgf::Board<char>(9, 9, BLANK), next_sub_r(-1), next_sub_c(-1) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            main_grid[i][j] = BLANK;
        }
    }
}

bool UltimateTicTacToe_Board::check_3x3_win(char sym, int start_r, int start_c) const {
    for (int i = 0; i < 3; ++i) {
        if (board[start_r + i][start_c] == sym &&
            board[start_r + i][start_c + 1] == sym &&
            board[start_r + i][start_c + 2] == sym) return true;

        if (board[start_r][start_c + i] == sym &&
            board[start_r + 1][start_c + i] == sym &&
            board[start_r + 2][start_c + i] == sym) return true;
    }

    if (board[start_r][start_c] == sym &&
        board[start_r + 1][start_c + 1] == sym &&
        board[start_r + 2][start_c + 2] == sym) return true;

    if (board[start_r][start_c + 2] == sym &&
        board[start_r + 1][start_c + 1] == sym &&
        board[start_r + 2][start_c] == sym) return true;

    return false;
}

bool UltimateTicTacToe_Board::is_subboard_full(int sub_r, int sub_c) const {
    int start_r = sub_r * 3;
    int start_c = sub_c * 3;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[start_r + i][start_c + j] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

bool UltimateTicTacToe_Board::check_main_win(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (main_grid[i][0] == sym && main_grid[i][1] == sym && main_grid[i][2] == sym) return true;
        if (main_grid[0][i] == sym && main_grid[1][i] == sym && main_grid[2][i] == sym) return true;
    }
    if (main_grid[0][0] == sym && main_grid[1][1] == sym && main_grid[2][2] == sym) return true;
    if (main_grid[0][2] == sym && main_grid[1][1] == sym && main_grid[2][0] == sym) return true;

    return false;
}

bool UltimateTicTacToe_Board::is_main_full() const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (main_grid[i][j] == BLANK) return false;
        }
    }
    return true;
}

bool UltimateTicTacToe_Board::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }

    int sub_r = r / 3;
    int sub_c = c / 3;

    if (main_grid[sub_r][sub_c] != BLANK) {
        return false;
    }

    if (next_sub_r != -1 && (sub_r != next_sub_r || sub_c != next_sub_c)) {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;

    if (check_3x3_win(sym, sub_r * 3, sub_c * 3)) {
        main_grid[sub_r][sub_c] = sym;
    }
    else if (is_subboard_full(sub_r, sub_c)) {
        main_grid[sub_r][sub_c] = DRAW_MARK;
    }

    int target_r = r % 3;
    int target_c = c % 3;

    if (main_grid[target_r][target_c] == BLANK) {
        next_sub_r = target_r;
        next_sub_c = target_c;
    }
    else {
        next_sub_r = -1;
        next_sub_c = -1;
    }

    return true;
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateTicTacToe_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

bool UltimateTicTacToe_Board::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    return check_main_win(sym);
}

bool UltimateTicTacToe_Board::is_draw(const bgf::Player<char>& player) const {
    return (is_main_full() && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> UltimateTicTacToe_Board::clone() const {
    return std::make_unique<UltimateTicTacToe_Board>(*this);
}

std::vector<bgf::Move<char>> UltimateTicTacToe_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] != BLANK) continue;

            int sub_r = r / 3;
            int sub_c = c / 3;
            if (main_grid[sub_r][sub_c] != BLANK) continue;

            if (next_sub_r != -1 && (sub_r != next_sub_r || sub_c != next_sub_c)) continue;

            moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}
// ==================== UltimateTicTacToe_UI ====================

UltimateTicTacToe_UI::UltimateTicTacToe_UI(std::shared_ptr<UltimateTicTacToe_Board> board_ptr)
    : bgf::ConsoleUI<char>(9), ult_board(std::move(board_ptr)) {
}

void UltimateTicTacToe_UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    const auto& mg = ult_board->get_main_grid();
    std::cout << "\n=== Main 3x3 Meta-Board Status ===\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "  ";
        for (int j = 0; j < 3; ++j) {
            char mark = (mg[i][j] == ' ') ? '.' : mg[i][j];
            std::cout << "[" << mark << "] ";
        }
        std::cout << "\n";
    }

    std::cout << "\n      0   1   2     3   4   5     6   7   8\n";
    std::cout << "    =========================================\n";
    for (int r = 0; r < 9; ++r) {
        std::cout << " " << r << "  |";
        for (int c = 0; c < 9; ++c) {
            std::cout << " " << matrix[r][c] << " ";
            if (c % 3 == 2) std::cout << "|";
            else std::cout << ":";
        }
        std::cout << "\n";
        if (r % 3 == 2) {
            std::cout << "    =========================================\n";
        }
        else {
            std::cout << "    |---+---+---|---+---+---|---+---+---|\n";
        }
    }

    int nr = ult_board->get_next_sub_r();
    int nc = ult_board->get_next_sub_c();
    if (nr == -1) {
        std::cout << ">> Active Sub-Board: ANY available sub-board!\n";
    }
    else {
        std::cout << ">> Active Sub-Board: (" << nr << ", " << nc << ") -> Rows ["
            << nr * 3 << ".." << nr * 3 + 2 << "], Cols ["
            << nc * 3 << ".." << nc * 3 + 2 << "]\n";
    }
}

std::optional<bgf::Move<char>> UltimateTicTacToe_UI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row (0-8) and col (0-8): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 8 || c < 0 || c > 8) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid coordinates. Enter row (0-8) and col (0-8): ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}

// ==================== Main Runner ====================

void run_ultimate_tictactoe() {
    auto board = std::make_shared<UltimateTicTacToe_Board>();
    auto ui = std::make_shared<UltimateTicTacToe_UI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}