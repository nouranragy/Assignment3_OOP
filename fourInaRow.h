#pragma once

#include"BoardGame_Framework.h"
#include<array>
#include<memory>
#include<optional>
#include<string>
#include<vector>

using namespace std;

class fourInaRow : public bgf::Board<char>
{
   private:
      static constexpr char BLANK = ' ';
   public:
      static constexpr int ROWS = 6;
      static constexpr int COLS = 7;
      fourInaRow();
      bool update_board(const bgf::Move<char>& move) override;
      bool is_win(const bgf::Player<char>& player) const override;
      bool is_lose(const bgf::Player<char> &player) const override;
      bool is_draw(const bgf::Player<char> &player) const override;
      bool has_four(char sym) const;
      char get_cell(int r, int c) const;
      bool undo_move(const bgf::Move<char>& move);
      unique_ptr<bgf::Board<char>> clone() const override;
      vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class fourInaRowAIplayer : public bgf::Player<char>
{
   private:
      static constexpr int MAX_DEPTH = 6;
      char opponent_sympol() const;
      int evaluate_window(char c0, char c1, char c2, char c3, char ai_sym, char opp_sym) const;
      int evaluate_board(const fourInaRow &sim_board) const;
      int minimax(fourInaRow &sim_board, int depth, int alpha, int beta, bool is_maximizing) const;
   public:
      fourInaRowAIplayer(string name, char symbol);
      optional<bgf::Move<char>> choose_move() override;
};
class fourInaRowConsoleUI : public bgf::ConsoleUI<char>
{
   public:
   fourInaRowConsoleUI();
   array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
   optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};