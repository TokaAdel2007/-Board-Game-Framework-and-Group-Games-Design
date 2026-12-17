#include "FourInARow_Game.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>


FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInARowBoard::get_drop_row(int col) const {
    if (col < 0 || col >= columns) return -1;
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::has_four_in_a_row(char symbol) const {
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));


    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r][c + 1] == s &&
                board[r][c + 2] == s && board[r][c + 3] == s) {
                return true;
            }
        }
    }


    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == s && board[r + 1][c] == s &&
                board[r + 2][c] == s && board[r + 3][c] == s) {
                return true;
            }
        }
    }


    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s &&
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) {
                return true;
            }
        }
    }


    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == s && board[r - 1][c + 1] == s &&
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    int row = get_drop_row(col);
    if (row == -1 || sym == BLANK) {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four_in_a_row(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !has_four_in_a_row(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    static constexpr int col_order[7] = { 3, 2, 4, 1, 5, 0, 6 };

    for (int c : col_order) {
        int r = get_drop_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}



FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), static_cast<char>(std::toupper(static_cast<unsigned char>(symbol))), bgf::PlayerType::AI) {
}

char FourInARowSmartAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourInARowSmartAIPlayer::score_window(const std::array<char, 4>& window) const {
    char ai = this->symbol;
    char opp = opponent_symbol();

    int ai_cnt = 0, opp_cnt = 0, empty_cnt = 0;
    for (char cell : window) {
        if (cell == ai) ++ai_cnt;
        else if (cell == opp) ++opp_cnt;
        else ++empty_cnt;
    }

    int score = 0;
    if (ai_cnt == 4) score += 10000;
    else if (ai_cnt == 3 && empty_cnt == 1) score += 15;
    else if (ai_cnt == 2 && empty_cnt == 2) score += 4;

    if (opp_cnt == 3 && empty_cnt == 1) score -= 20;

    return score;
}
int FourInARowSmartAIPlayer::evaluate_board(const FourInARowBoard& b) const {
    const auto& grid = b.get_board_matrix();
    int score = 0;


    int center_col = b.get_columns() / 2;
    int center_count = 0;
    for (int r = 0; r < b.get_rows(); ++r) {
        if (grid[r][center_col] == this->symbol) ++center_count;
    }
    score += center_count * 6;


    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c <= b.get_columns() - 4; ++c) {
            score += score_window({ grid[r][c], grid[r][c + 1], grid[r][c + 2], grid[r][c + 3] });
        }
    }


    for (int r = 0; r <= b.get_rows() - 4; ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            score += score_window({ grid[r][c], grid[r + 1][c], grid[r + 2][c], grid[r + 3][c] });
        }
    }


    for (int r = 0; r <= b.get_rows() - 4; ++r) {
        for (int c = 0; c <= b.get_columns() - 4; ++c) {
            score += score_window({ grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2], grid[r + 3][c + 3] });
        }
    }

    for (int r = 3; r < b.get_rows(); ++r) {
        for (int c = 0; c <= b.get_columns() - 4; ++c) {
            score += score_window({ grid[r][c], grid[r - 1][c + 1], grid[r - 2][c + 2], grid[r - 3][c + 3] });
        }
    }

    return score;
}

int FourInARowSmartAIPlayer::alphabeta(FourInARowBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    if (sim_board.has_four_in_a_row(this->symbol)) {
        return 100000 + depth;
    }
    if (sim_board.has_four_in_a_row(opponent_symbol())) {
        return -100000 - depth;
    }
    if (sim_board.get_valid_moves(this->symbol).empty() || depth == MAX_DEPTH) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int value = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            value = std::max(value, alphabeta(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = std::max(alpha, value);
            if (alpha >= beta) break;
        }
        return value;
    }
    else {
        int value = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            value = std::min(value, alphabeta(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = std::min(beta, value);
            if (alpha >= beta) break;
        }
        return value;
    }
}

std::optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move() {
    const bgf::Board<char>* raw_board = this->get_board_ptr();
    const FourInARowBoard* fir_board = dynamic_cast<const FourInARowBoard*>(raw_board);
    if (!fir_board) return std::nullopt;

    auto cloned = fir_board->clone();
    FourInARowBoard* sim_board = dynamic_cast<FourInARowBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates.front();

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = alphabeta(*sim_board, 0, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}


FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowSmartAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid column. Enter a number between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}