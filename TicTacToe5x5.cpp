#include "TicTacToe5x5.h"
#include <algorithm>
#include <iostream>
#include <limits>

TicTacToe5x5_Board::TicTacToe5x5_Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool TicTacToe5x5_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // زوّدنا n_moves >= 24 عشان اللعبة تقف عند 24 حركة
    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int TicTacToe5x5_Board::count_three(char s) const {
    int count = 0;

    // 1. أفقي (كل صف فيه 3 احتمالات: أعمدة 0..2)
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                ++count;
        }
    }

    // 2. رأسي (كل عمود فيه 3 احتمالات: صفوف 0..2)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
                ++count;
        }
    }

    // 3. قطر رئيسي (\)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                ++count;
        }
    }

    // 4. قطر عكسي (/)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
                ++count;
        }
    }

    return count;
}

bool TicTacToe5x5_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_three(s) > count_three(opp);
}

bool TicTacToe5x5_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    int x_score = count_three('X');
    int o_score = count_three('O');

    std::cout << "\n--- Final Score (3-in-a-row) ---\n";
    std::cout << "Player X: " << x_score << " | Player O: " << o_score << "\n";

    if (x_score > o_score) {
        std::cout << "Player X has more sequences!\n";
    }
    else if (o_score > x_score) {
        std::cout << "Player O has more sequences!\n";
    }

    // ترجع true لو متعادلين، أو لو الخصم هو اللي كسب في الحركة 24 عشان اللعبة تقف متكملش للحركة 25
    return !is_win(player);
}
bool TicTacToe5x5_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> TicTacToe5x5_Board::clone() const {
    return std::make_unique<TicTacToe5x5_Board>(*this);
}

std::vector<bgf::Move<char>> TicTacToe5x5_Board::get_valid_moves(char symbol) const {
    if (n_moves >= 24) return {};

    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== TicTacToe5x5_AIPlayer ====================

TicTacToe5x5_AIPlayer::TicTacToe5x5_AIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char TicTacToe5x5_AIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int TicTacToe5x5_AIPlayer::minimax(TicTacToe5x5_Board& sim_board, int depth, int max_depth, bool is_maximizing) const {
    char opp = opponent_symbol();
    int my_score = sim_board.count_three(this->symbol);
    int opp_score = sim_board.count_three(opp);

    // لو وصلنا للعمق المحدد أو خلصنا الـ 24 حركة بنقيّم البوردة بفرق النقط
    if (depth >= max_depth || sim_board.get_n_moves() >= 24) {
        return (my_score - opp_score) * 10;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, max_depth, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opp)) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, max_depth, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> TicTacToe5x5_AIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = board->clone();
    auto* sim_board = dynamic_cast<TicTacToe5x5_Board*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    const int MAX_DEPTH = 3; // عمق التفكير: 3 خطوات لقدام (سريع وذكي)

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, MAX_DEPTH, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== TicTacToe5x5_UI ====================

TicTacToe5x5_UI::TicTacToe5x5_UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToe5x5_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<TicTacToe5x5_AIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> TicTacToe5x5_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// ==================== Main Runner ====================

void run_5x5_tictactoe() {
    auto ui = std::make_shared<TicTacToe5x5_UI>();
    auto board = std::make_shared<TicTacToe5x5_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}