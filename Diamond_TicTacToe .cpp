#include "Diamond_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, '.') {}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != '.' || (s != 'X' && s != 'O')) return false;
    board[r][c] = s;
    ++n_moves;
    return true;
}

bool DiamondBoard::has_line(char s, int len, int d) const {
    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            bool match = true;
            for (int k = 0; k < len; ++k) {
                int x = r + k * dx[d], y = c + k * dy[d];
                if (!in_bounds(x, y) || board[x][y] != s) { match = false; break; }
            }
            if (match) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int d3 = 0; d3 < 4; ++d3)
        for (int d4 = 0; d4 < 4; ++d4)
            if (d3 != d4 && has_line(s, 3, d3) && has_line(s, 4, d4)) return true;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 25; }

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (board[r][c] == '.') moves.emplace_back(r, c, s);
    return moves;
}

DiamondSmartPlayer::DiamondSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

bool DiamondSmartPlayer::wins_after(const std::vector<std::vector<char>>& state, char s) const {
    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};
    auto line_exists = [&](int len, int dir) {
        for (int r = 0; r < 5; ++r) for (int c = 0; c < 5; ++c) {
            bool ok = true;
            for (int k = 0; k < len; ++k) {
                int x = r + k * dx[dir], y = c + k * dy[dir];
                if (x < 0 || x >= 5 || y < 0 || y >= 5 || state[x][y] != s) { ok = false; break; }
            }
            if (ok) return true;
        }
        return false;
    };
    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b && line_exists(3, a) && line_exists(4, b)) return true;
    return false;
}

int DiamondSmartPlayer::evaluate(const std::vector<std::vector<char>>& state, char s) const {
    char opponent = (s == 'X') ? 'O' : 'X';
    if (wins_after(state, s)) return 100000;
    if (wins_after(state, opponent)) return -100000;

    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};
    int score = 0;
    for (int len : {3, 4}) {
        for (int d = 0; d < 4; ++d) {
            for (int r = 0; r < 5; ++r) for (int c = 0; c < 5; ++c) {
                int mine = 0, theirs = 0;
                for (int k = 0; k < len; ++k) {
                    int x = r + k * dx[d], y = c + k * dy[d];
                    if (x < 0 || x >= 5 || y < 0 || y >= 5) { mine = -99; break; }
                    if (state[x][y] == s) ++mine;
                    else if (state[x][y] == opponent) ++theirs;
                }
                if (mine >= 0 && theirs == 0) score += (len == 3 ? 3 : 4) * mine * mine;
                if (theirs > 0 && mine == 0) score -= (len == 3 ? 3 : 4) * theirs * theirs;
            }
        }
    }
    score += 4 - (std::abs(2 - 0) + std::abs(2 - 0)); // neutral constant; center bonus below
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (state[r][c] == s) score += 5 - (std::abs(2-r) + std::abs(2-c));
    return score;
}

std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    const auto* b = dynamic_cast<const DiamondBoard*>(get_board_ptr());
    if (!b) return std::nullopt;
    auto state = b->get_board_matrix();
    auto moves = b->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int bestScore = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> bestMoves;

    for (const auto& move : moves) {
        int r = move.get_x(), c = move.get_y();
        state[r][c] = symbol;
        int score = evaluate(state, symbol);
        if (score < 100000) {
            // Strongly prefer moves that stop an immediate opponent win.
            bool opponentCanWin = false;
            for (int rr = 0; rr < 5 && !opponentCanWin; ++rr)
                for (int cc = 0; cc < 5 && !opponentCanWin; ++cc)
                    if (state[rr][cc] == '.') {
                        state[rr][cc] = opponent;
                        opponentCanWin = wins_after(state, opponent);
                        state[rr][cc] = '.';
                    }
            if (opponentCanWin) score -= 50000;
        }
        state[r][c] = '.';
        if (score > bestScore) { bestScore = score; bestMoves.clear(); bestMoves.push_back(move); }
        else if (score == bestScore) bestMoves.push_back(move);
    }
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> pick(0, static_cast<int>(bestMoves.size()) - 1);
    return bestMoves[pick(rng)];
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
            players[i] = std::make_shared<DiamondSmartPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n";
    for (int r = 0; r < 5; ++r) {
        int spaces = (r < 2) ? 2-r : (r > 2 ? r-2 : 0);
        std::cout << std::string(spaces * 3, ' ');
        for (int c = 0; c < 5; ++c) std::cout << "[" << matrix[r][c] << "] ";
        std::cout << "\n";
    }
    std::cout << "\n";
}
