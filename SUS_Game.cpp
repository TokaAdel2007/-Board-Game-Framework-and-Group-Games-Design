#include "SUS_Game.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK),
    move_owners(3, std::vector<char>(3, BLANK)) {
}

int SUSBoard::count_sus_sequences() const {
    int count = 0;


    for (int r = 0; r < 3; ++r) {
        if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S') {
            ++count;
        }
    }


    for (int c = 0; c < 3; ++c) {
        if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S') {
            ++count;
        }
    }


    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        ++count;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        ++count;
    }

    return count;
}

void SUSBoard::recalculate_scores_from_scratch() {
    s_score = 0;
    u_score = 0;
    std::vector<std::vector<int>> line_points(3, std::vector<int>(3, 0));

    auto add_line_if_sus = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
        if (board[r1][c1] == 'S' && board[r2][c2] == 'U' && board[r3][c3] == 'S') {
            // Credit the player who completed the sequence (most recent placer among the 3 cells)
            char owner = BLANK;
            if (move_owners[r1][c1] != BLANK) owner = move_owners[r1][c1];
            if (move_owners[r2][c2] != BLANK) owner = move_owners[r2][c2];
            if (move_owners[r3][c3] != BLANK) owner = move_owners[r3][c3];

            if (owner == 'S') ++s_score;
            else if (owner == 'U') ++u_score;
        }
        };

    for (int r = 0; r < 3; ++r) add_line_if_sus(r, 0, r, 1, r, 2);
    for (int c = 0; c < 3; ++c) add_line_if_sus(0, c, 1, c, 2, c);
    add_line_if_sus(0, 0, 1, 1, 2, 2);
    add_line_if_sus(0, 2, 1, 1, 2, 0);
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK ||(sym != 'S' && sym != 'U')) {
        return false;
    }

    int before_sus = count_sus_sequences();
    board[x][y] = sym;
    move_owners[x][y] = sym;
    ++n_moves;
    int after_sus = count_sus_sequences();

    int gained = after_sus - before_sus;
    if (gained > 0) {
        if (sym == 'S') s_score += gained;
        else u_score += gained;
    }

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    int before_sus = count_sus_sequences();
    char placed_sym = board[x][y];
    board[x][y] = BLANK;
    move_owners[x][y] = BLANK;
    --n_moves;
    int after_sus = count_sus_sequences();

    int lost = before_sus - after_sus;
    if (lost > 0) {
        if (placed_sym == 'S') s_score = std::max(0, s_score - lost);
        else u_score = std::max(0, u_score - lost);
    }

    return true;
}

int SUSBoard::get_score_for_symbol(char symbol) const {
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    return (s == 'S') ? s_score : u_score;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score_for_symbol(s) > get_score_for_symbol(opp);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score_for_symbol(s) == get_score_for_symbol(opp);
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}


SUSSmartAIPlayer::SUSSmartAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), static_cast<char>(std::toupper(static_cast<unsigned char>(symbol))), bgf::PlayerType::AI) {
}

char SUSSmartAIPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSSmartAIPlayer::minimax(SUSBoard& sim_board, int depth, bool is_maximizing) const {
    if (sim_board.get_n_moves() == 9) {
        int my_pts = sim_board.get_score_for_symbol(this->symbol);
        int opp_pts = sim_board.get_score_for_symbol(opponent_symbol());
        int diff = my_pts - opp_pts;
        if (diff > 0) return 100 + diff * 10 - depth;
        if (diff < 0) return -100 + diff * 10 + depth;
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = std::max(best, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best = std::min(best, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SUSSmartAIPlayer::choose_move() {
    const bgf::Board<char>* raw_board = this->get_board_ptr();
    const SUSBoard* sus_board = dynamic_cast<const SUSBoard*>(raw_board);
    if (!sus_board) return std::nullopt;

    auto cloned = sus_board->clone();
    SUSBoard* sim_board = dynamic_cast<SUSBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

char SUSConsoleUI::prompt_fixed_letter(const std::string& label) {
    char ch = 'S';
    std::cout << "Choose fixed letter for " << label << " (S or U): ";
    while (!(std::cin >> ch) || (std::toupper(static_cast<unsigned char>(ch)) != 'S' &&
        std::toupper(static_cast<unsigned char>(ch)) != 'U')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 'S' or 'U': ";
    }
    return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char sym = prompt_fixed_letter(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSSmartAIPlayer>(name, sym);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1"),
        create_player("Player 2")
    };
}
std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (Letter: " << player.get_symbol()
        << "), enter row and col (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}