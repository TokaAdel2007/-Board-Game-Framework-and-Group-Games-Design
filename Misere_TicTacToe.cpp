#include "Misere_TicTacToe.h"
#include <algorithm>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, '.') {}

bool MisereBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != '.' || (s != 'X' && s != 'O')) return false;
    board[r][c] = s;
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false; // In Misere, completing three marks means losing, not winning.
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_three('X') && !has_three('O');
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == '.') moves.emplace_back(r, c, s);
    return moves;
}

MisereSmartPlayer::MisereSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int MisereSmartPlayer::minimax(std::vector<std::vector<char>>& state, char turn, char ai) const {
    auto has_three_local = [&](char s) {
        for (int i = 0; i < 3; ++i) {
            if (state[i][0] == s && state[i][1] == s && state[i][2] == s) return true;
            if (state[0][i] == s && state[1][i] == s && state[2][i] == s) return true;
        }
        return (state[0][0] == s && state[1][1] == s && state[2][2] == s) ||
               (state[0][2] == s && state[1][1] == s && state[2][0] == s);
    };

    if (has_three_local('X')) return ai == 'X' ? -10 : 10;
    if (has_three_local('O')) return ai == 'O' ? -10 : 10;

    bool full = true;
    for (const auto& row : state)
        for (char cell : row)
            if (cell == '.') full = false;
    if (full) return 0;

    bool maximizing = (turn == ai);
    int best = maximizing ? -100 : 100;
    char next = (turn == 'X') ? 'O' : 'X';

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (state[r][c] != '.') continue;
            state[r][c] = turn;
            int score = minimax(state, next, ai);
            state[r][c] = '.';
            if (maximizing) best = std::max(best, score);
            else best = std::min(best, score);
        }
    }
    return best;
}

std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move() {
    const auto* b = dynamic_cast<const MisereBoard*>(get_board_ptr());
    if (!b) return std::nullopt;
    auto state = b->get_board_matrix();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int bestScore = -100;
    std::optional<bgf::Move<char>> bestMove;

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (state[r][c] != '.') continue;
            state[r][c] = symbol;
            int score = minimax(state, opponent, symbol);
            state[r][c] = '.';
            if (score > bestScore) {
                bestScore = score;
                bestMove = bgf::Move<char>(r, c, symbol);
            }
        }
    }
    return bestMove;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string name = prompt_player_name(i == 0 ? "Player 1" : "Player 2");
        bgf::PlayerType type = prompt_player_type(name);
        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        else
            players[i] = std::make_shared<MisereSmartPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
