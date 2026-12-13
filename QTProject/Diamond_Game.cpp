#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7,7, BLOCKED) {
        int start_col[7] = {3, 2, 1, 0, 1, 2, 3};
        int end_col[7] = {3, 4, 5, 6, 5, 4, 3};
        for (int i =0; i< 7; ++i){
            for (int j = start_col[i]; j <= end_col[i]; ++j){
                board[i][j] = BLANK;
            }
        
        }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == BLOCKED) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int DiamondBoard::count_lines(char s, int length) const {
    int dr[4] = { 0 , 1 , 1 , 1 };
    int dc[4] = { 1 , 0 , 1 , -1 };
    int count = 0;

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4; ++d) {
                bool match = true;
                for (int k = 1; k < length; ++k) {
                    int nr = r+k*dr[d];
                    int nc = c+k*dc[d];
                    if (!in_bounds(nr,nc) || board[nr][nc] != s) {
                        match=false;
                        break;
                    }
                }
                if (match) ++count;
            }
        }
    }
    return count;
}

int DiamondBoard::get_win_direction(char s, int length) const {
    int dr[4] = { 0 , 1 , 1 , 1 };
    int dc[4] = { 1 , 0 , 1 , -1 };

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4; ++d) {
                bool match = true;
                for (int k = 1; k < length; ++k) {
                    int nr = r+k*dr[d];
                    int nc = c+k*dc[d];
                    if (!in_bounds(nr , nc ) || board[nr][nc] != s) {
                        match = false;
                        break;
                    }
                }
                if (match) return d;
            }
        }
    }
    return -1;
}

bool DiamondBoard::has_line(char s, int length, int skip_dir) const {
    int dr[4] = { 0 , 1 , 1 , 1 };
    int dc[4] = { 1 , 0 , 1 , -1 };

    for (int r=0; r<7; ++r) {
        for (int c=0; c<7; ++c) {
            if (board[r][c] != s) continue;

            for (int d=0; d<4; ++d) {
                if (d == skip_dir) continue;

                bool match = true;
                for (int k = 1; k < length; ++k) {
                    int nr = r + k*dr[d];
                    int nc = c + k*dc[d];
                    if (!in_bounds(nr , nc) || board[nr][nc] != s) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }

    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int dir4 = get_win_direction(s , 4);
    if (dir4 == -1) return false;

    return has_line(s , 3 , dir4);
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves ==25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate(const DiamondBoard& sim_board) const {
    char opp =opponent_symbol();
    int my_score =sim_board.count_lines(this->symbol, 4)*10 + sim_board.count_lines(this->symbol , 3)*3;
    int opp_score =sim_board.count_lines(opp , 4)*10 + sim_board.count_lines(opp , 3)*3;
    return my_score - opp_score;
}

int DiamondMinimaxPlayer::minimax(DiamondBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent" , opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 + depth;
    if (sim_board.is_win(opp_probe)) return -100 - depth;
    if (sim_board.is_draw(self_probe) || depth== 0) {
        return evaluate(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score =minimax(sim_board , depth - 1 , alpha , beta , false);
            sim_board.undo_move(move);

            best_score =std::max(best_score, score);
            alpha =std::max(alpha, score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score =std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score =minimax(sim_board , depth - 1 , alpha , beta , true);
            sim_board.undo_move(move);

            best_score =std::min(best_score , score);
            beta =std::min(beta, score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const DiamondBoard* board = static_cast<const DiamondBoard*>(this->get_board_ptr());
    if (!board) return std::nullopt;

    DiamondBoard sim_board = *board;
    std::vector<bgf::Move<char>> candidates = sim_board.get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score =std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates[0];

    for (const auto& move : candidates) {
        sim_board.update_board(move);
        int score = minimax(sim_board, 3 , std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}