#include "WordTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>

#include "WordTicTacToe.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <algorithm>
#include <limits>
#include <random>

// ==================== WordTicTacToe_Board ====================

WordTicTacToe_Board::WordTicTacToe_Board()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary("dic.txt");
}

void WordTicTacToe_Board::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << ". Make sure it is in the project folder.\n";
        return;
    }

    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& c : word) {
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }
            dictionary.insert(word);
        }
    }
}

bool WordTicTacToe_Board::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToe_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordTicTacToe_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordTicTacToe_Board::has_winning_word() const {
    for (int i = 0; i < 3; ++i) {
        std::string row_word = { board[i][0], board[i][1], board[i][2] };
        if (is_valid_word(row_word)) return true;

        std::string col_word = { board[0][i], board[1][i], board[2][i] };
        if (is_valid_word(col_word)) return true;
    }

    std::string diag1 = { board[0][0], board[1][1], board[2][2] };
    if (is_valid_word(diag1)) return true;

    std::string diag2 = { board[0][2], board[1][1], board[2][0] };
    if (is_valid_word(diag2)) return true;

    return false;
}

bool WordTicTacToe_Board::is_win(const bgf::Player<char>& /*player*/) const {
    return has_winning_word();
}

bool WordTicTacToe_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> WordTicTacToe_Board::clone() const {
    return std::make_unique<WordTicTacToe_Board>(*this);
}

std::vector<bgf::Move<char>> WordTicTacToe_Board::get_valid_moves(char /*symbol*/) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; ++c) {
                    moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return moves;
}

int WordTicTacToe_Board::count_two_letter_threats() const {
    int threats = 0;
    auto check_line = [&](char a, char b, char c) {
        int empty_count = (a == BLANK) + (b == BLANK) + (c == BLANK);
        if (empty_count != 1) return;

        for (char letter = 'A'; letter <= 'Z'; ++letter) {
            std::string candidate = {
                (a == BLANK) ? letter : a,
                (b == BLANK) ? letter : b,
                (c == BLANK) ? letter : c
            };
            if (is_valid_word(candidate)) {
                ++threats;
                break;
            }
        }
        };

    for (int i = 0; i < 3; ++i) {
        check_line(board[i][0], board[i][1], board[i][2]);
        check_line(board[0][i], board[1][i], board[2][i]);
    }
    check_line(board[0][0], board[1][1], board[2][2]);
    check_line(board[0][2], board[1][1], board[2][0]);

    return threats;
}
// ==================== WordTicTacToe_AIPlayer ====================

WordTicTacToe_AIPlayer::WordTicTacToe_AIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> WordTicTacToe_AIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = board->clone();
    auto* sim_board = dynamic_cast<WordTicTacToe_Board*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> all_moves = sim_board->get_valid_moves(this->symbol);
    if (all_moves.empty()) return std::nullopt;

    for (const auto& move : all_moves) {
        sim_board->update_board(move);
        bool wins_now = sim_board->has_winning_word();
        sim_board->undo_move(move);

        if (wins_now) {
            return move;
        }
    }

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> safe_best_moves;

    for (const auto& move : all_moves) {
        sim_board->update_board(move);
        int threats_given_to_opponent = sim_board->count_two_letter_threats();
        sim_board->undo_move(move);

        int score = -threats_given_to_opponent * 10;

        if (score > best_score) {
            best_score = score;
            safe_best_moves.clear();
            safe_best_moves.push_back(move);
        }
        else if (score == best_score) {
            safe_best_moves.push_back(move);
        }
    }

    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, safe_best_moves.size() - 1);
    return safe_best_moves[dist(rng)];
}

// ==================== WordTicTacToe_UI ====================

WordTicTacToe_UI::WordTicTacToe_UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTicTacToe_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordTicTacToe_AIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordTicTacToe_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}

// ==================== Main Runner ====================

void run_word_tictactoe() {
    auto ui = std::make_shared<WordTicTacToe_UI>();
    auto board = std::make_shared<WordTicTacToe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}