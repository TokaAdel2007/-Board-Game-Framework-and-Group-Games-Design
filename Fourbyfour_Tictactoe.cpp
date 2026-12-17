#include "FourByFour_TicTacToe.h"
#include <algorithm>
#include <cstdlib>

static const int DX[4] = { 0, 1, 1, 1 };
static const int DY[4] = { 1, 0, 1, -1 };

// ---------------- Board ----------------
FourByFourBoard::FourByFourBoard() : Board<char>(4, 4, ' ') {
    // Starting positions (4 tokens each)
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const Move<char>& m) {
    if (!m.has_origin()) return false;
    int fx = *m.get_from_x(), fy = *m.get_from_y();
    int tx = m.get_x(), ty = m.get_y();
    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != m.get_symbol()) return false;      // must move your own token
    if (board[tx][ty] != ' ') return false;                  // target must be empty
    if (std::abs(fx - tx) + std::abs(fy - ty) != 1) return false; // one step, no diagonal/jump
    board[fx][fy] = ' ';
    board[tx][ty] = m.get_symbol();
    n_moves++;
    return true;
}

bool FourByFourBoard::undo_move(const Move<char>& m) {
    if (!m.has_origin()) return false;
    board[*m.get_from_x()][*m.get_from_y()] = m.get_symbol();
    board[m.get_x()][m.get_y()] = ' ';
    n_moves--;
    return true;
}

bool FourByFourBoard::has_three(char s) const {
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

int FourByFourBoard::potential(char s) const {
    int count = 0;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            for (int d = 0; d < 4; ++d) {
                int mine = 0, blank = 0; bool valid = true;
                for (int k = 0; k < 3; ++k) {
                    int x = i + k * DX[d], y = j + k * DY[d];
                    if (!in_bounds(x, y)) { valid = false; break; }
                    if (board[x][y] == s) mine++;
                    else if (board[x][y] == ' ') blank++;
                }
                if (valid && mine == 2 && blank == 1) count++;
            }
    return count;
}

bool FourByFourBoard::is_win(const Player<char>& p) const {
    return has_three(p.get_symbol());
}

bool FourByFourBoard::is_draw(const Player<char>& p) const {
    char opp = (p.get_symbol() == 'X') ? 'O' : 'X';
    if (has_three(p.get_symbol())) return false;
    return n_moves >= MAX_MOVES || get_valid_moves(opp).empty();
}

std::unique_ptr<Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    const int ax[4] = { -1, 1, 0, 0 }, ay[4] = { 0, 0, -1, 1 };
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == symbol)
                for (int d = 0; d < 4; ++d) {
                    int nx = i + ax[d], ny = j + ay[d];
                    if (in_bounds(nx, ny) && board[nx][ny] == ' ')
                        moves.emplace_back(nx, ny, symbol, i, j);
                }
    return moves;
}

// ---------------- Smart AI ----------------
FourByFour_AIPlayer::FourByFour_AIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int FourByFour_AIPlayer::minimax(FourByFourBoard& sim, int depth, int alpha, int beta, bool maximizing) {
    char me = symbol, opp = (symbol == 'X') ? 'O' : 'X';
    if (sim.has_three(me))  return 1000 + depth;
    if (sim.has_three(opp)) return -1000 - depth;
    if (depth == 0) return sim.potential(me) - sim.potential(opp);

    auto moves = sim.get_valid_moves(maximizing ? me : opp);
    if (moves.empty()) return 0;

int best = maximizing ? -100000 : 100000;
for (auto& m : moves) {
    sim.update_board(m);
    int score = minimax(sim, depth - 1, alpha, beta, !maximizing);
    sim.undo_move(m);
    if (maximizing) { best = std::max(best, score); alpha = std::max(alpha, score); }
    else { best = std::min(best, score); beta = std::min(beta, score); }
    if (beta <= alpha) break;   // alpha-beta pruning
}
return best;
}

std::optional<Move<char>> FourByFour_AIPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;
    FourByFourBoard sim(*static_cast<const FourByFourBoard*>(boardPtr)); // work on a copy
    auto moves = sim.get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    const int DEPTH = 5;
    int bestScore = -100000; size_t bestIdx = 0;
    for (size_t i = 0; i < moves.size(); ++i) {
        sim.update_board(moves[i]);
        int score = minimax(sim, DEPTH - 1, -100000, 100000, false);
        sim.undo_move(moves[i]);
        if (score > bestScore) { bestScore = score; bestIdx = i; }
    }
    return moves[bestIdx];
}

// ---------------- UI ----------------
FourByFour_UI::FourByFour_UI() : ConsoleUI<char>(3) {}

std::array<std::shared_ptr<Player<char>>, 2> FourByFour_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    for (int i = 0; i < 2; ++i) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        PlayerType t = prompt_player_type(label);
        if (t == PlayerType::RANDOM)  players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        else if (t == PlayerType::AI) players[i] = std::make_shared<FourByFour_AIPlayer>(name, symbols[i]);
        else                          players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}

std::optional<Move<char>> FourByFour_UI::get_human_move(const Player<char>& player) {
    int fr, fc, tr, tc;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << ") enter: from_row from_col to_row to_col : ";
    if (!(std::cin >> fr >> fc >> tr >> tc)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return Move<char>(tr, tc, player.get_symbol(), fr, fc);
}

// ---------------- Run ----------------
void run_FourByFour_game() {
    auto ui = std::make_shared<FourByFour_UI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}