#include <iostream>
#include <limits>
#include <memory>

#include "BoardGame_Framework.h"
#include "Numerical_TicTacToe.h"
#include "Memory_TicTacToe.h"
#include "Fourbyfour_Tictactoe.h"
#include "Pyramid_Tictactoe.h"
#include "Misere_TicTacToe.h"
#include "Diamond_TicTacToe.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "TicTacToe5x5.h"
#include "WordTicTacToe.h"
#include "UltimateTicTacToe.h"

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "3. 4x4 Tic-Tac-Toe\n"
            << "4. Pyramid Tic-Tac-Toe\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "6. Diamond Tic-Tac-Toe\n"
            << "7. SUS (3x3)\n"
            << "8. Four-in-a-row (6x7)\n"
            << "9. 5x5 Tic-Tac-Toe\n"
            << "10. Word Tic-Tac-Toe\n"
            << "11. Ultimate Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {
        case 1:
            start_numerical_game();
            break;

        case 2:
            run_memory_tictactoe();
            break;

        case 3:
            run_FourByFour_game();
            break;

        case 4:
            run_Pyramid_game();
            break;

        case 5:
            play_misere();
            break;

        case 6:
            play_diamond();
            break;

        case 7:
            play_sus();
            break;

        case 8:
            play_four_in_a_row();
            break;

        case 9:
            run_5x5_tictactoe();
            break;

        case 10:
            run_word_tictactoe();
            break;

        case 11:
            run_ultimate_tictactoe();
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}