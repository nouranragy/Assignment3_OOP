#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class SUSboard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int sScore = 0;
    int uScore = 0;
    int susCounter() const;

public:
    SUSboard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    int get_score(char symbol) const;
    bool undo_move(const bgf::Move<char> &move) override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SUSMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(SUSboard &sim_board, bool is_maximizing) const;

public:
    SUSMinimaxPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};
class SUSconsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSconsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
