#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TicTacToe5x5Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int  SIZE = 5;
    // The game stops after 24 moves (12 per player), so exactly one cell stays empty
    static constexpr int  MAX_MOVES = 24;
    
    // (sequences of s) - (sequences of the other symbol); shared by is_win, is_lose and is_draw.
    int score_difference(char s) const;
public:
   TicTacToe5x5Board();

   bool update_board(const bgf::Move<char>& move) override;
   bool undo_move(const bgf::Move<char>& move) override;
   bool is_win(const bgf::Player<char>& player) const override;
   bool is_lose(const bgf::Player<char>& player) const override;
   bool is_draw(const bgf::Player<char>& player) const override;

   std::unique_ptr<bgf::Board<char>> clone() const override;
   std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
   
   // Count the 3-in-a-row sequences of symbol s (publlic so the AI can use it for evaluation).
   int count_lines(char s) const;
};

// chooses moves with depth_limited minimax and alpha-beta pruning
class TicTacToe5x5MiniMaxPlayer : public bgf::Player<char> {
private:
   // Search depth in plies (my move, opponent reply, my move). Kept small because the early board has up to 25 possible moves per level.
   static constexpr int MAX_DEPTH = 3;

   char opponent_symbol() const;
   int evaluate(const TicTacToe5x5Board& sim_board) const;
   int minimax(TicTacToe5x5Board& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
   TicTacToe5x5MiniMaxPlayer(std::string name, char symbol);
   std::optional<bgf::Move<char>> choose_move() override;
};

class TicTacToe5x5ConsoleUI : public bgf::ConsoleUI<char> {
public:
    TicTacToe5x5ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


