#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

SUSboard::SUSboard() : bgf::Board<char>(3, 3, BLANK) {}
int SUSboard::susCounter() const
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')++count;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')++count;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')++count;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')++count;
    return count;
}

bool SUSboard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK)return false;
    int before = susCounter();
    board[x][y] = symbol;
    ++n_moves;
    int after = susCounter();
    int pointers_earned = after - before;
    if (symbol == 'S')sScore += pointers_earned;
    else if (symbol == 'U')uScore += pointers_earned;
    return true;
}

bool SUSboard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9)return false;
    if (player.get_symbol() == 'S')return sScore > uScore;
    return sScore < uScore;
}

bool SUSboard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 9) return false;
    if (player.get_symbol() == 'S') return sScore < uScore;
    return sScore > uScore;
}

bool SUSboard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && sScore == uScore;
}

int SUSboard::get_score(char sym) const
{
    return (sym == 'S') ? sScore : uScore;
}

bool SUSboard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK)return false;
    char sym = board[x][y];
    int before = susCounter();
    board[x][y] = BLANK;
    --n_moves;
    int after = susCounter();
    int points_lost = before - after;
    if (sym == 'S')sScore -= points_lost;
    else if (sym == 'U')uScore -= points_lost;
    return true;
}

unique_ptr<bgf::Board<char>> SUSboard::clone() const
{
    return make_unique<SUSboard>(*this);
}

vector<bgf::Move<char>> SUSboard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

//**************today************************************** */
SUSMinimaxPlayer::SUSMinimaxPlayer(string name, char symbol): bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}
char SUSMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'S') ? 'U' : 'S';
}
int SUSMinimaxPlayer::minimax(SUSboard &sim_board, bool is_maximizing) const
{
    if (sim_board.get_n_moves() == 9)
        return sim_board.get_score(this->symbol) - sim_board.get_score(opponent_symbol());

    if (is_maximizing)
    {
        int best_score = numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else
    {
        int best_score = numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move()
{
    const bgf::Board<char> *raw_board = this->get_board_ptr();
    if (!raw_board)return nullopt;

    auto cloned = raw_board->clone();
    auto *sim_board = dynamic_cast<SUSboard *>(cloned.get());
    if (!sim_board)return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())return nullopt;
    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);
        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
//****************************yesterday****************************** */
SUSconsoleUI::SUSconsoleUI() : bgf::ConsoleUI<char>(3) {}
array<shared_ptr<bgf::Player<char>>, 2> SUSconsoleUI::setup_players()
{
    auto create_player = [this](const string &label, char sym) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)return make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (type == bgf::PlayerType::AI)return make_shared<SUSMinimaxPlayer>(name, sym);
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return
        {
          create_player("Player S", 'S'),create_player("Player U", 'U')};
}
optional<bgf::Move<char>> SUSconsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}