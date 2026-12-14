#include "XO4x4.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>

// ==================== XO4x4Board ====================

XO4x4Board::XO4x4Board()
    : bgf::Board<char>(4, 4, BLANK) {

    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


bool XO4x4Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    auto origin = move.get_origin();

    if (!origin || !in_bounds(x, y)) {
        return false;
    }

    int from_x = origin->first;
    int from_y = origin->second;

    if (!in_bounds(from_x, from_y)) {
        return false;
    }

    if (board[from_x][from_y] != sym || board[x][y] != BLANK) {
        return false;
    }

    int distance = abs(x - from_x) + abs(y - from_y);

    if (distance != 1) {
        return false;
    }

    board[from_x][from_y] = BLANK;
    board[x][y] = sym;

    ++n_moves;
    return true;
}


bool XO4x4Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    auto origin = move.get_origin();

    if (!origin || !in_bounds(x, y)) {
        return false;
    }

    int from_x = origin->first;
    int from_y = origin->second;

    if (!in_bounds(from_x, from_y)) {
        return false;
    }

    if (board[x][y] != sym || board[from_x][from_y] != BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    board[from_x][from_y] = sym;

    --n_moves;

    return true;
}

bool XO4x4Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {

            // Horizontal
            if (board[i][j] == s &&
                board[i][j + 1] == s &&
                board[i][j + 2] == s) {
                return true;
            }

            // Vertical
            if (board[j][i] == s &&
                board[j + 1][i] == s &&
                board[j + 2][i] == s) {
                return true;
            }
        }
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {

            if (board[i][j] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j + 2] == s) {
                return true;
            }

            if (board[i][j + 2] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j] == s) {
                return true;
            }
        }
    }

    return false;
}

bool XO4x4Board::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player) || is_lose(player)) {
        return false;
    }

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

std::unique_ptr<bgf::Board<char>> XO4x4Board::clone() const {
    return std::make_unique<XO4x4Board>(*this);
}

std::vector<bgf::Move<char>> XO4x4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {

            if (board[i][j] == symbol) {

                for (int k = 0; k < 4; ++k) {
                    int new_x = i + dx[k];
                    int new_y = j + dy[k];

                    if (in_bounds(new_x, new_y) &&
                        board[new_x][new_y] == BLANK) {

                        moves.emplace_back(
                            new_x, new_y, symbol, i, j
                            );
                    }
                }
            }
        }
    }

    return moves;
}


// ==================== XO4x4MinimaxPlayer ====================
XO4x4MinimaxPlayer::XO4x4MinimaxPlayer(
    std::string name, char symbol
    )
    : bgf::Player<char>(
          std::move(name),
          symbol,
          bgf::PlayerType::AI
          ) {
}

char XO4x4MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int XO4x4MinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
    ) const {

    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
        );

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
        );

    if (sim_board.is_win(self_probe))
        return 10 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 10;


    const bgf::Player<char>& last_mover = is_maximizing ? opp_probe : self_probe;
    if (sim_board.is_draw(last_mover))
        return 0;

    auto self_moves = sim_board.get_valid_moves(this->symbol);
    auto opp_moves = sim_board.get_valid_moves(opponent_symbol());

    if (self_moves.empty() && opp_moves.empty())
        return 0;

    const int MAX_DEPTH = 4;

    if (depth >= MAX_DEPTH) {
        return static_cast<int>(self_moves.size())
        - static_cast<int>(opp_moves.size());
    }

    if (is_maximizing) {
        if (self_moves.empty())
            return 0;

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : self_moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {
        if (opp_moves.empty())
            return 0;

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : opp_moves) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(move);
            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>> XO4x4MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== XO4x4ConsoleUI ====================

XO4x4ConsoleUI::XO4x4ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XO4x4ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XO4x4MinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>>
XO4x4ConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int from_x, from_y;
    int to_x, to_y;

    std::cout << player.get_name()
              << " (" << player.get_symbol() << "), enter your move:\n";

    std::cout << "Enter old row and column (0 to 3): ";

    if (!(std::cin >> from_x >> from_y)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
            );
        return std::nullopt;
    }

    std::cout << "Enter new row and column (0 to 3): ";

    if (!(std::cin >> to_x >> to_y)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
            );
        return std::nullopt;
    }

    if (from_x < 0 || from_x > 3 ||
        from_y < 0 || from_y > 3 ||
        to_x < 0 || to_x > 3 ||
        to_y < 0 || to_y > 3) {
        return std::nullopt;
    }

    return bgf::Move<char>(
        to_x, to_y, player.get_symbol(), from_x, from_y
        );

}