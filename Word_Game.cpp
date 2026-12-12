#include "Word_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

static constexpr bool ALLOW_REVERSE = true;

// ==================== WordBoard ====================

std::unordered_set<std::string> WordBoard::dictionary;
bool WordBoard::dictionary_loaded = false;

bool WordBoard::load_dictionary(const std::string& path) {
    if (dictionary_loaded) return true;

    std::ifstream file(path);
    if(!file.is_open()) {
        return false;
    }

    std::string word;
    while (file >> word)
    {
        
        if(word.size() != 3) continue;
        bool ok = true;
        for (char& ch : word) {
            if (!std::isalpha(static_cast<unsigned char>(ch))) { ok = false;break; }
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        if (ok) dictionary.insert(word);
    }
    dictionary_loaded = true;
    return true;
}

bool WordBoard::is_word(const std::string& word) {
    return dictionary.find(word) != dictionary.end(); 
}

// The Constructor triggers the dictionary lload: later boards (and copies ) reuse it.
WordBoard::WordBoard() 
   : bgf::Board<char>(3,3,BLANK) {
    load_dictionary();
   }

// Places a letter in an empty cell. Here the move's symbol is the letter chosen by the player.
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();
     if(!std::isalpha(static_cast<unsigned char>(letter))) return false;
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;

}

// Reverse of update_board: the minimax uses it to take back a trial move.
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
// Checks one line of three cells: all must be filled and the letters, read forward or backward(ALLOW_REVERSE), must from a dictionary word.
bool WordBoard::line_is_word(char a,char b, char c) const {
    if (a== BLANK || b == BLANK || c== BLANK) return false;

    std::string forward = {a, b, c};
    if(is_word(forward)) return true;

    if(ALLOW_REVERSE) {
        std::string backward = {c, b, a};
        return is_word(backward);
    }
    return false;
}

bool WordBoard::has_word() const {
    for (int i = 0; i < 3; ++i) {
        if (line_is_word(board[i][0], board[i][1], board[i][2])) return true;
        if (line_is_word(board[0][i], board[1][i], board[2][i])) return true;
    }
    return line_is_word(board[0][0], board[1][1], board[2][2])
    || line_is_word(board[0][2], board[1][1], board[2][0]) ;
}

// Any word on the board is a win for the player who just moved.
bool WordBoard::is_win(const bgf::Player<char>&) const {
     return has_word();
}

//Draw: the board is full and no word was formed.
bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// Return 26 letter moves (A-Z) per empty cell; used by Randomplayer
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) continue;
            for ( char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(i, j, letter);
            }
        }
    }
    return moves;
}

// ==================== WordMinimaxPlayer ====================

WordMiniMaxPlayer::WordMiniMaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {

    }


// Minimax with alpha-beta pruning. Score: 100 - depth (AI word), depth - 100 (opponent word), 
//or 0 (draw/max_depth), subtracting depth makes the AI prefer quicker wins and delay losses
int WordMiniMaxPlayer::minimax(WordBoard& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const {
    if (depth >= max_depth) return 0;

    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(this->symbol);
    if(moves.empty()) return 0;

    bgf::Player<char> probe("probe", this->symbol, bgf::PlayerType::AI);

    if(is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for(const auto& move : moves) {
            sim_board.update_board(move);
            int score ;
            if (sim_board.is_win(probe)) score = 100 - depth;
            else if (sim_board.is_draw(probe)) score = 0;
            else score = minimax(sim_board, depth + 1, max_depth, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, score);
            // Prune: the minimizing player already has a better option elsewhere
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for(const auto& move : moves) {
            sim_board.update_board(move);
            int score ;
            if (sim_board.is_win(probe)) score = depth - 100;
            else if (sim_board.is_draw(probe)) score = 0;
            else score = minimax(sim_board, depth + 1, max_depth, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, score);
            // Prune: the maximizing player already has a better option elsewhere
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

//Picks the best minimax move (random on ties, often 0) by coping the board once and undoing each trial move.
std::optional<bgf::Move<char>> WordMiniMaxPlayer::choose_move() {
    const WordBoard* board = static_cast<const WordBoard*> (this->get_board_ptr());
    if(!board) return std::nullopt;

    WordBoard sim_board = *board;
    std::vector<bgf::Move<char>> candidates = sim_board.get_valid_moves(this->symbol);
    if(candidates.empty()) return std::nullopt;

    int empty_cells = 9 - sim_board.get_n_moves();
// first move has 234 options (9x26); search depth 2 early, and depth 6 when <= 3 empty cells remain.
    int max_depth = (empty_cells <= 3) ? 6:2;

    bgf::Player<char> probe("probe", this->symbol, bgf::PlayerType::AI);

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves ;

    for (const auto& move : candidates) {
        sim_board.update_board(move);
        int score;
        // A move that completes a word wins immediately
        if(sim_board.is_win(probe)) score = 100;
       else if(sim_board.is_draw(probe)) score = 0; 
       else score = minimax(sim_board, 1,max_depth, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board.undo_move(move);

        if(score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score){
            best_moves.push_back(move);

        }
    }
    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, best_moves.size() - 1);
    return best_moves[dist(rng)];
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {

}

// Asks for each player's name/type; 'X' and 'O' are only placeholder identities; the letters come from the moves.
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
      std::string name = prompt_player_name(label);
      bgf::PlayerType type = prompt_player_type(label);

      switch (type) {
        case bgf::PlayerType::RANDOM:
           return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
           return std::make_shared<WordMiniMaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
           return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
          
      }
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

//Asks for row, column (0 to 2) and a letter (A to Z), rrepeating until the input is valid.
// the letter is converted to uppercase
std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter row, column (0 to 2) and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2  || !std::isalpha(static_cast<unsigned char>(letter)))  
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2, then a letter: ";

    }
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
    
}
