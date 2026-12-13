#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:

    static constexpr char BLANK = '.';
    static constexpr char BLOCKED = '#';
    bool has_line(char s, int length, int skip_dir = -1) const;
    int get_win_direction(char s, int length) const;

public:

    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int count_lines(char s, int length) const;
};

class DiamondMinimaxPlayer : public bgf::Player<char> {
private:

    char opponent_symbol() const;
    int evaluate(const DiamondBoard& sim_board) const;
    int minimax(DiamondBoard& sim_board , int depth , int alpha , int beta , bool is_maximizing) const;

public:

    DiamondMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:

    DiamondConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};