#include "Obstacles_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== ObstaclesBoard ====================

ObstaclesBoard::ObstaclesBoard()
    : bgf::Board<char>(6, 6, BLANK ) {
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    if(n_moves%2 == 0){
        add_obstacles();
    }
    return true;
}

bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OBSTACLE){
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    constexpr int WIN_LEN = 4;

    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != s) continue;

            for (int dir = 0; dir < 4; ++dir) {
                int count = 1;
                for (int step = 1; step < WIN_LEN; ++step) {
                    int ni = i + dx[dir] * step;
                    int nj = j + dy[dir] * step;
                    if (!in_bounds(ni, nj) || board[ni][nj] != s){
                        break;
                    }
                    ++count;
                }
                if (count == WIN_LEN) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
    return std::make_unique<ObstaclesBoard>(*this);
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((rows * columns) - n_moves );

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

void ObstaclesBoard::add_obstacles() {
    std::vector<bgf::Move<char>> empty_cells = get_valid_moves(BLANK);
    if(empty_cells.empty()){
        return;
    }

    std::shuffle(empty_cells.begin(), empty_cells.end(), randomObstacles);

    int obstacles_to_add = std::min(2, static_cast<int>(empty_cells.size()));
    for(int i = 0; i < obstacles_to_add; ++i) {
        int ox = empty_cells[i].get_x();
        int oy = empty_cells[i].get_y();
        board[ox][oy] = OBSTACLE;
    }

    
}

// ==================== ObstaclesMinimaxPlayer ====================

ObstaclesMinimaxPlayer::ObstaclesMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {

    }

char ObstaclesMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int ObstaclesMinimaxPlayer::evaluate_board(const bgf::Board<char>& board) const {
    char self_sym = this->symbol;
    char opp_sym = opponent_symbol();
    int rows = board.get_rows();
    int cols = board.get_columns();

    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    auto score_window = [&](int self_count, int opp_count) -> int {
        if(self_count > 0 && opp_count > 0) return 0;
        if(self_count == 3) return 50;
        if(self_count == 2) return 10;
        if(self_count == 1) return 1;
        if(opp_count == 3) return -60;
        if(opp_count == 2) return -12;
        if(opp_count == 1) return -1;
        return 0 ;
    };

    int total_score = 0;

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < cols; ++j) {
            for(int dir = 0; dir < 4; ++dir) {
                int end_x = i + dx[dir] * 3;
                int end_y = j + dy[dir] * 3;
                if(!board.in_bounds(end_x, end_y)) continue;

                int self_count = 0; 
                int opp_count = 0;
                bool blocked = false;

                for(int step = 0; step < 4; ++step) {
                    char cell = board.get_cell(i + dx[dir] * step, j + dy[dir] * step);
                    if(cell == ObstaclesBoard::OBSTACLE) {
                        blocked = true;
                        break;
                    }
                    if (cell == self_sym) ++self_count;
                    else if (cell == opp_sym) ++opp_count;
                }

                if (!blocked) {
                    total_score += score_window(self_count, opp_count);
                }
            }
        }
    }
    return total_score;
}

int ObstaclesMinimaxPlayer::minimax(const bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if(depth >= MAX_DEPTH) return evaluate_board(sim_board);

    if(is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            auto next_board = sim_board.clone();
            next_board->update_board(move);
            best_score = std::max(best_score, minimax(*next_board, depth + 1, false));

        }
        return best_score;
    }
    else{
        int best_score = std::numeric_limits<int>::max();
        for(const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            auto next_board = sim_board.clone();
            next_board->update_board(move);
            best_score = std::min(best_score, minimax(*next_board, depth + 1, true));
        }
        return best_score;
    }
    
}

std::optional<bgf::Move<char>> ObstaclesMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if(!board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {
        auto sim_board = board->clone();
        if (!sim_board) return std::nullopt;

        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, best_moves.size() - 1);
    return best_moves[dist(rng)];
}



// ==================== ObstaclesConsoleUI ====================
ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
      std::string name = prompt_player_name(label);
      bgf::PlayerType type = prompt_player_type(label);

      switch (type) {
        case bgf::PlayerType::RANDOM:
           return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
           return std::make_shared<ObstaclesMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
      << ") , enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5 ) 
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";

    }

    return bgf::Move<char>(x, y, player.get_symbol());
    
}
 