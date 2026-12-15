#include "TicTacToe5x5_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

// ==================== TicTacToe5x5Board ====================

TicTacToe5x5Board::TicTacToe5x5Board()
    : bgf::Board<char>(SIZE, SIZE, BLANK) {

    }

    // places move symbol on a valid empty cell; returns false if out-of-bounds, occupied, or past move 24 (last cell stays empty).
bool TicTacToe5x5Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(n_moves >= MAX_MOVES) return false;
    if(!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
    }

    // Exact reverse of update_board (clear the cell, decrements n_moves).
    // the minimax relies on this to restore the board after trying a move.
bool TicTacToe5x5Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// counts 3-in-a-row sequencces of symbol a across all 4 direction; 4-in-a-row counts as two overlapping sequences.
int TicTacToe5x5Board::count_lines(char s) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    int count = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            //start only from symbol s cells lookinng forward (right,down , diagonals) so each run is counted once.
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4 ; ++d) {
                bool match = true;
                for(int k = 1; k < 3; ++k) {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) {
                        match = false;
                        break;
                    }
                }
                if (match) ++count;
            }
        }
    }
    return count;
}
// Sequences count of a s minus the opponent's; a + value means s is ahead. 
int TicTacToe5x5Board::score_difference(char s) const {
    char opp = (s == 'X') ? 'O' : 'X';
    return count_lines(s) - count_lines(opp);
}

// The game is decided only after the last (24th) mmove (otherwise false), is_win checks if the player has more sequences than the opponent.
bool TicTacToe5x5Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    return score_difference(player.get_symbol()) > 0;
}

//is_lose true if the player has fewer sequences; needed because the final mover can trial, making the opponent win.
bool TicTacToe5x5Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    return score_difference(player.get_symbol()) < 0;
}

//is_draw: both players have the same number of sequeneces.
bool TicTacToe5x5Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    return score_difference(player.get_symbol()) ==  0;
}

std::unique_ptr<bgf::Board<char>> TicTacToe5x5Board::clone() const {
    return std::make_unique<TicTacToe5x5Board>(*this);
}
// Lists every empty cell as a move for the given symbol (empty once the game is over).
// used by RandomPlayer and by the AI
std::vector<bgf::Move<char>> TicTacToe5x5Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if(n_moves >= MAX_MOVES) return moves;
    moves.reserve(SIZE * SIZE - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== TicTacToe5x5MinimaxPlayer ====================

TicTacToe5x5MiniMaxPlayer::TicTacToe5x5MiniMaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {

    }

char TicTacToe5x5MiniMaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X' ;
}

// Heuristic score from current player's view (positive = good for me): evaluates all 3-cell windows.
// (rows, cols, diagonals) as (my potential - opponent's potential) to score non-terminal states.
int TicTacToe5x5MiniMaxPlayer::evaluate(const TicTacToe5x5Board& sim_board) const {

    const char me = this->symbol;
    const char opp = opponent_symbol();

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    // weights: the closer a window is to a finished sequence, the more it is worth
    constexpr int COMPLETE = 10;
    constexpr int TWO_AND_BLANK = 3;
    constexpr int ONE_AND_TWO_BLANKS = 1;

    int total = 0;
    for (int r = 0; r < sim_board.get_rows(); ++r) {
        for (int c = 0; c < sim_board.get_columns(); ++c)  {
            for (int d = 0; d < 4; ++d) {
                // skip windows that would run off the board (checking that far end cell is enough)
                if (!sim_board.in_bounds(r + 2 * dr[d], c + 2 * dc[d])) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 3;++k) {
                    char cell = sim_board.get_cell(r + k *dr[d], c + k * dc[d]);
                    if (cell == me) ++mine;
                    else if (cell == opp) ++theirs;
                }
                int blanks = 3 - mine - theirs;

                // A window holding both symbols can never become a sequence for either player, so it is ignored.
                if (mine > 0 && theirs > 0) continue;

                if(mine == 3) total += COMPLETE;
                else if (mine == 2 && blanks == 1) total += TWO_AND_BLANK;
                else if (mine == 1 && blanks == 2) total += ONE_AND_TWO_BLANKS;
                else if (theirs == 3) total -= COMPLETE;
                else if(theirs == 2 && blanks == 1) total -= TWO_AND_BLANK;
                else if(theirs == 1 && blanks == 2) total -= ONE_AND_TWO_BLANKS;

            }
        }
    }
    return total;

}

//Depth-limited minimax with alpha-beta pruning (positive = good for me). Uses actual score * 100 at
// game end (24 moves ), falls back to evaluate() at MAX_DEPTH, and prunes irrelevant branches
int TicTacToe5x5MiniMaxPlayer::minimax(TicTacToe5x5Board& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    if (sim_board.get_n_moves() >= 24) {
        return (sim_board.count_lines(this->symbol) - sim_board.count_lines(opponent_symbol())) * 100;
    }
    if (depth >= MAX_DEPTH) {
        return evaluate(sim_board);
    }

    if(is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for(const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, score);
            //Purne: the minimizing player already already has a better option elsewhere
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for(const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, score);
            //Purne: the maxmizing player already already has a better option elsewhere
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

// Evaluates all legel moves via minimax and picks randomly among top-scoring ties for variety.
// Copies the read-only board once and reuses it via paired update_board/undo_move calls.
std::optional<bgf::Move<char>> TicTacToe5x5MiniMaxPlayer::choose_move() {
    const TicTacToe5x5Board* board = static_cast<const TicTacToe5x5Board*> (this->get_board_ptr());
    if(!board) return std::nullopt;

    TicTacToe5x5Board sim_board = *board;
    std::vector<bgf::Move<char>> candidates = sim_board.get_valid_moves(this->symbol);
    if(candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves ;

    for (const auto& move : candidates) {
        sim_board.update_board(move);
        int score = minimax(sim_board, 1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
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

// ==================== TicTacToe5x5ConsoleUI ====================

TicTacToe5x5ConsoleUI::TicTacToe5x5ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Asks for each player's name and type and creates the matching playerز
std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToe5x5ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
      std::string name = prompt_player_name(label);
      bgf::PlayerType type = prompt_player_type(label);

      switch (type) {
        case bgf::PlayerType::RANDOM:
           return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
           return std::make_shared<TicTacToe5x5MiniMaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
           return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
          
      }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Asks a human player for row and column (0 to 4) and repeats until the input is valid.
// Whether the cell is free is checked later by update_board.
std::optional<bgf::Move<char>> TicTacToe5x5ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
      << ") , enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4 ) 
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";

    }

    return bgf::Move<char>(x, y, player.get_symbol());
    
}


