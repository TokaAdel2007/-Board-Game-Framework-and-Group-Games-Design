#include "Pyramid_TicTacToe.h"
#include <algorithm>

static const int DX[4] = { 0, 1, 1, 1 };
static const int DY[4] = { 1, 0, 1, -1 };

// ---------------- Board ----------------
PyramidBoard::PyramidBoard() : Board<char>(3, 5, '#') {
    board[0][2] = '_';                                   // top
    for (int j = 1; j <= 3; ++j) board[1][j] = '_';      // middle row
    for (int j = 0; j <= 4; ++j) board[2][j] = '_';      // base
}

bool PyramidBoard::update_board(const Move<char>& m) {
    int x = m.get_x(), y = m.get_y();
    if (!in_bounds(x, y) || board[x][y] != '_') return false; // outside pyramid or taken
    board[x][y] = m.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const Move<char>& m) {
    board[m.get_x()][m.get_y()] = '_';
    n_moves--;
    return true;
}

bool PyramidBoard::has_three(char s) const {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            for (int d = 0; d < 4; ++d) {
                bool ok = true;
                for (int k = 0; k < 3 && ok; ++k) {
                    int x = i + k * DX[d], y = j + k * DY[d];
                    if (!in_bounds(x, y) || board[x][y] != s) ok = false;
                }
                if (ok) return true;
            }
    return false;
}

bool PyramidBoard::is_win(const Player<char>& p) const { return has_three(p.get_symbol()); }

bool PyramidBoard::is_draw(const Player<char>& p) const {
    return n_moves == 9 && !has_three(p.get_symbol());
}

std::unique_ptr<Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == '_') moves.emplace_back(i, j, symbol);
    return moves;
}

// Hide the '#' cells so the pyramid shape is visible
std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    auto m = board;
    for (auto& row : m) for (auto& c : row) if (c == '#') c = ' ';
    return m;
}

// ---------------- Smart AI ----------------
Pyramid_AIPlayer::Pyramid_AIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int Pyramid_AIPlayer::minimax(PyramidBoard& sim, int depth, bool maximizing) {
    char me = symbol, opp = (symbol == 'X') ? 'O' : 'X';
    if (sim.has_three(me))  return 10 + depth;   // faster win = better
    if (sim.has_three(opp)) return -10 - depth;
    auto moves = sim.get_valid_moves(maximizing ? me : opp);
    if (moves.empty()) return 0;                 // draw

    int best = maximizing ? -100 : 100;
    for (auto& m : moves) {
        sim.update_board(m);
        int score = minimax(sim, depth + 1, !maximizing);
        sim.undo_move(m);
        best = maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<Move<char>> Pyramid_AIPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;
    PyramidBoard sim(*static_cast<const PyramidBoard*>(boardPtr));
    auto moves = sim.get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int bestScore = -1000; size_t bestIdx = 0;
    for (size_t i = 0; i < moves.size(); ++i) {
        sim.update_board(moves[i]);
        int score = minimax(sim, 1, false);
        sim.undo_move(moves[i]);
        if (score > bestScore) { bestScore = score; bestIdx = i; }
    }
    return moves[bestIdx];
}

// ---------------- UI ----------------
Pyramid_UI::Pyramid_UI() : ConsoleUI<char>(3) {}

std::array<std::shared_ptr<Player<char>>, 2> Pyramid_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    for (int i = 0; i < 2; ++i) {

std::string label = std::string("Player ") + symbols[i];
std::string name = prompt_player_name(label);
PlayerType t = prompt_player_type(label);
if (t == PlayerType::RANDOM)  players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
else if (t == PlayerType::AI) players[i] = std::make_shared<Pyramid_AIPlayer>(name, symbols[i]);
else                          players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}

std::optional<Move<char>> Pyramid_UI::get_human_move(const Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row col : ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}

void run_Pyramid_game() {
    auto ui = std::make_shared<Pyramid_UI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}