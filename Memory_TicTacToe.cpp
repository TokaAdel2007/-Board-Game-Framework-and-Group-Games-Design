#include "Memory_TicTacToe.h"

// ==================== MemoryBoard ====================
MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MemoryBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y)) return false;
    if (board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_line(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> shown(3, std::vector<char>(3, ' '));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            shown[i][j] = (board[i][j] == BLANK) ? ' ' : '#';
    return shown;
}

// ==================== MemoryConsoleUI ====================
MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        // Smart AI is not implemented for this game yet -> uses Random
        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// ==================== Run the game ====================
void run_memory_tictactoe() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}