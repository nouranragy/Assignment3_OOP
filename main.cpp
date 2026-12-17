
#include <limits>
#include "BoardGame_Framework.h"
#include "Infinity_Game.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "XO_Game.h"
#include "Memory_XO.h"
#include "Obstacles_Game.h"
#include "SUS.h"
#include "fourInaRow.h"
#include "TicTacToe5x5_Game.h"
#include "Word_Game.h"
#include "Pyramid_XO.h"
#include "XO4x4.h"
#include <iostream>
#include <string>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_obstacles() {
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS() {
    auto ui = std::make_shared<SUSconsoleUI>();
    auto board = std::make_shared<SUSboard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fourInaRow() {
    auto ui = std::make_shared<fourInaRowConsoleUI>();
    auto board = std::make_shared<fourInaRow>();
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

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_tictactoe5x5() {
    auto ui = std::make_shared<TicTacToe5x5ConsoleUI>();
    auto board = std::make_shared<TicTacToe5x5Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {

    static bool dictionary_ready = false;

    if (!dictionary_ready) {
        std::string path;
        std::cout << "Enter the dictionary file name (press Enter for dic.txt):";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, path);
        if (path.empty()) path = "dic.txt";

        if (!WordBoard::load_dictionary(path)) {
            std::cout << "Error: could not open \"" << path << "\". Put it in the same folder you run the program from.\n";
            return;
        }
        dictionary_ready = true;
    }

    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_XO4x4() {
    auto ui = std::make_shared<XO4x4ConsoleUI>();
    auto board = std::make_shared<XO4x4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Memory X-O (3x3)\n"
            << "3. Obstacles X-O (6x6)\n"
            << "4. Classic SUS (3x3)\n"
            << "5. Four In a Row (6x7)\n"
            << "6. Misere X-O (3x3)\n"
            << "7. Diamond X-O (6x6)\n"
            << "8. Infinity X-O (Infinite)\n"
            << "9. Tic-Tac-Toe (5x5)\n"
            << "10. Word Tic-Tac-Toe\n"
            << "11. Pyramid XO\n"
            << "12. XO 4x4\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_memory_xo();
            break;
        case 3:
            play_obstacles();
            break;
        case 4:
            play_SUS();
            break;
        case 5:
            play_fourInaRow();
            break;
        case 6:
            play_misere();
            break;
        case 7:
            play_diamond();
            break;
        case 8:
            play_infinity();
            break;
        case 9:
            play_tictactoe5x5();
            break;
        case 10:
            play_word();
            break;
        case 11:
            play_pyramid();
            break;
        case 12:
            play_XO4x4();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
