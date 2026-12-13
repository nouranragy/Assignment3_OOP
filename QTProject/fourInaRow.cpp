#include"fourInaRow.h"
#include<algorithm>
#include<cmath>
#include<iostream>
#include<limits>

using namespace std;

fourInaRow::fourInaRow() : bgf::Board<char>(ROWS, COLS, BLANK){}
bool fourInaRow::update_board(const bgf::Move<char>& move)
{
    int col = move.get_y();
    char symbol = move.get_symbol();
    if (col < 0 || col >= columns || board[0][col] != BLANK) return false;
    for (int r = rows - 1; r >= 0; --r)
    {
        if(board[r][col] == BLANK)
        {
            board[r][col] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false;
}
bool fourInaRow::undo_move(const bgf::Move<char>& move)
{
    int col = move.get_y();
    if (col < 0|| col >= columns) return false;
    for(int r = 0; r < rows; ++r)
    {
        if(board[r][col] != BLANK)
        {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}
char fourInaRow::get_cell(int r, int c) const
{
    return board[r][c];
}
bool fourInaRow::has_four(char sym) const
{
    for (int r = 0; r < ROWS; ++r)
    {
        for (int c = 0; c <= COLS - 4; ++c)
        {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;
        }
    }
    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;
        }
    }
    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c <= columns - 4; ++c)
        {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                return true;
        }
    }
    for (int r = 3; r < rows; ++r)
    {
        for (int c = 0; c <= columns - 4; ++c)
        {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym && board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym)
                return true;
        }
    }
    return false;
}
bool fourInaRow::is_win(const bgf::Player<char>& player) const
{
    return has_four(player.get_symbol());
}
bool fourInaRow::is_lose(const bgf::Player<char>& player) const
{
    char opp = (player.get_symbol() == 'R') ? 'Y' : 'R';
    return has_four(opp);
}
bool fourInaRow::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == (rows * columns) && !has_four('R') && !has_four('Y');
}
unique_ptr<bgf::Board<char>> fourInaRow::clone() const
{
    return make_unique<fourInaRow>(*this);
}
vector<bgf::Move<char>> fourInaRow::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c)
    {
        if (board[0][c] == BLANK)
        {
            for (int r = rows - 1; r >= 0; --r)
            {
                if (board[r][c] == BLANK)
                {
                    moves.emplace_back(r, c, symbol);
                    break;
                }
            }
        }
    }
    return moves;
}
fourInaRowAIplayer::fourInaRowAIplayer(string name, char symbol) : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI){}
char fourInaRowAIplayer::opponent_sympol() const
{
    return (this-> symbol == 'R') ? 'Y' : 'R';
}
int fourInaRowAIplayer::evaluate_window(char c0, char c1, char c2, char c3, char ai_sym, char opp_sym) const
{
    char cells[4] = {c0, c1, c2, c3};
    int ai_count = 0, opp_count = 0, blank_count = 0;
    for (char cell : cells)
    {
        if (cell == ai_sym)++ai_count;
        else if (cell == opp_sym)++opp_count;
        else++blank_count;
    }
    if (ai_count == 4)return 1000;
    if (ai_count == 3 && blank_count == 1)return 5;
    if (ai_count == 2 && blank_count == 2)return 2;
    if (opp_count == 3 && blank_count == 1)return -8;
    return 0;
}
int fourInaRowAIplayer::evaluate_board(const fourInaRow &sim_board) const
{
    char ai_sym = this->symbol;
    char opp_sym = opponent_sympol();
    int score = 0;
    for (int r = 0; r < fourInaRow::ROWS; ++r)
    {
        if (sim_board.get_cell(r, fourInaRow::COLS / 2) == ai_sym) score += 3;
    }
    for (int r = 0; r < fourInaRow::ROWS; ++r)
    {
        for (int c = 0; c <= fourInaRow::COLS - 4; ++c)
        {
            score += evaluate_window(sim_board.get_cell(r, c), sim_board.get_cell(r, c + 1), sim_board.get_cell(r, c + 2), sim_board.get_cell(r, c + 3),ai_sym, opp_sym);
        }
    }
    for (int r = 0; r <= fourInaRow::ROWS - 4; ++r)
    {
        for (int c = 0; c < fourInaRow::COLS; ++c)
        {
            score += evaluate_window(sim_board.get_cell(r, c), sim_board.get_cell(r + 1, c),sim_board.get_cell(r + 2, c), sim_board.get_cell(r + 3, c),ai_sym, opp_sym);
        }
    }
    for (int r = 0; r <= fourInaRow::ROWS - 4; ++r)
    {
        for (int c = 0; c <= fourInaRow::COLS - 4; ++c)
        {
            score += evaluate_window(sim_board.get_cell(r, c), sim_board.get_cell(r + 1, c + 1),sim_board.get_cell(r + 2, c + 2), sim_board.get_cell(r + 3, c + 3), ai_sym, opp_sym);
        }
    }
    for (int r = 3; r < fourInaRow::ROWS; ++r)
    {
        for (int c = 0; c <= fourInaRow::COLS - 4; ++c)
        {
            score += evaluate_window(sim_board.get_cell(r, c), sim_board.get_cell(r - 1, c + 1),sim_board.get_cell(r - 2, c + 2), sim_board.get_cell(r - 3, c + 3),ai_sym, opp_sym);
        }
    }
    return score;
}
int fourInaRowAIplayer::minimax(fourInaRow &sim_board, int depth, int alpha, int beta, bool is_maximizing) const
{
    char ai_sym = this->symbol;
    char opp_sym = opponent_sympol();
    const int center = fourInaRow::COLS / 2;
    if(sim_board.has_four(ai_sym)) return 10000 + depth;
    if(sim_board.has_four(opp_sym)) return - 10000 - depth;
    if(sim_board.get_n_moves() == fourInaRow::ROWS * fourInaRow::COLS) return 0;
    if (depth ==0) return evaluate_board(sim_board);
    if (is_maximizing)
    {
        int best_score = numeric_limits<int>::min();
        auto moves = sim_board.get_valid_moves(ai_sym);
        sort(moves.begin(), moves.end(), [center](const auto &a, const auto &b) {return abs(a.get_y() - center) < abs(b.get_y() - center);});
        for (const auto &move : moves)
        {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth - 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = max(alpha, best_score);
            if (alpha >= beta) break;
        }
        return best_score;
    }
    else
    {
        int best_score = numeric_limits<int>::max();
        auto moves = sim_board.get_valid_moves(opp_sym);
        sort(moves.begin(), moves.end(), [center](const auto &a, const auto &b) { return abs(a.get_y() - center) < abs(b.get_y() - center);});
        for (const auto &move : moves)
        {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth - 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = min(beta, best_score);
            if (alpha >= beta) break;
        }
        return best_score;
    }
}
optional<bgf::Move<char>> fourInaRowAIplayer::choose_move()
{
    const bgf::Board<char>* raw_board = this-> get_board_ptr();
    if (!raw_board) return nullopt;
    auto cloned = raw_board->clone();
    auto* sim_board = dynamic_cast<fourInaRow*>(cloned.get());
    if(!sim_board) return nullopt;
    auto candidates = sim_board->get_valid_moves(this->symbol);
    if(candidates.empty()) return nullopt;
    const int center = fourInaRow::COLS/2;
    sort(candidates.begin(), candidates.end(), [center](const auto &a, const auto &b){ return abs(a.get_y() - center) < abs(b.get_y() - center); });
    int best_score = numeric_limits<int>::min();
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();
    optional<bgf::Move<char>> best_move = candidates.front();
    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, MAX_DEPTH - 1, alpha, beta, false);
        sim_board->undo_move(move);
        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
        alpha = max(alpha, best_score);
    }
    return best_move;
}
fourInaRowConsoleUI::fourInaRowConsoleUI() :bgf::ConsoleUI<char>(3) {}
array<shared_ptr<bgf::Player<char>>, 2> fourInaRowConsoleUI::setup_players()
{
    auto create_player = [this](const string &label, char sym) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (type == bgf::PlayerType::AI)
            return make_shared<fourInaRowAIplayer>(name, sym);
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return{create_player("Player Red", 'R'), create_player("Player Yellow", 'Y')};
}
optional<bgf::Move<char>> fourInaRowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), choose a column (0 to " << fourInaRow::COLS - 1 << "): ";
    while (!(cin >> col) || col < 0 || col >= fourInaRow::COLS)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid column. Enter a number between 0 and " << fourInaRow::COLS - 1 << ": ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}