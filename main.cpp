#include<limits>
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_XO.h"
#include "Obstacles_Game.h"
#include"SUS.h"
#include"fourInaRow.h"
#include <iostream>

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

void play_obstacles(){
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS()
{
    auto ui = std::make_shared<SUSconsoleUI>();
    auto board = std::make_shared<SUSboard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_fourInaRow()
{
    auto ui = std::make_shared<fourInaRowConsoleUI>();
    auto board = std::make_shared<fourInaRow>();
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
            << "5. Four In a Row(6x7)\n"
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}