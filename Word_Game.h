#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <unordered_set>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    
    // The word list is static : it is loaded once and shared by every board, including the copies
    static std::unordered_set<std::string> dictionary;
    static bool dictionary_loaded;

    // True if the three letters of a line from a dictionary word.
    bool line_is_word(char a, char b, char c) const;
    // True if any row, column, or diagonal currently holds a valid word.
    bool has_word() const;
public:
   WordBoard();
    
   // Reades the dictionary file once: returns false if it cannot be opened.
    static bool load_dictionary(const std::string& path = "dic.txt");
    // Looks up an uppercase 3-letter string in the dictionary.
    static bool is_word(const std::string& word);

   bool update_board(const bgf::Move<char>& move) override;
   bool undo_move(const bgf::Move<char>& move) override;
   bool is_win(const bgf::Player<char>& player) const override;
   bool is_draw(const bgf::Player<char>& player) const override;

   std::unique_ptr<bgf::Board<char>> clone() const override;
   std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI with alpha-beta pruning.
class WordMiniMaxPlayer : public bgf::Player<char> {
private:
   int minimax(WordBoard& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const;

public:
   WordMiniMaxPlayer(std::string name, char symbol);
   std::optional<bgf::Move<char>> choose_move() override;
};

// Console interface, a human move here is (row, column, letter).
class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

