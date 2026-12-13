#include "FourInARowWindow.h"
#include "fourInaRow.h"
#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

FourInARowWindow::FourInARowWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Four in a Row");
    setAttribute(Qt::WA_DeleteOnClose);

    p1Type = new QComboBox(this);
    p2Type = new QComboBox(this);
    for (auto *box : {p1Type, p2Type})box->addItems({"Human", "Random", "AI"});
    p2Type->setCurrentIndex(2);
    newGameButton = new QPushButton("New Game", this);
    auto *topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel("P1 (Red):", this));
    topBar->addWidget(p1Type);
    topBar->addSpacing(12);
    topBar->addWidget(new QLabel("P2 (Yellow):", this));
    topBar->addWidget(p2Type);
    topBar->addStretch();
    topBar->addWidget(newGameButton);
    auto *grid = new QGridLayout();
    grid->setSpacing(4);
    for (int r = 0; r < ROWS; ++r)
    {
        for (int c = 0; c < COLS; ++c)
        {
            auto *btn = new QPushButton(this);
            btn->setFixedSize(60, 60);
            connect(btn, &QPushButton::clicked, this, [this, c]() { onColumnClicked(c); });
            grid->addWidget(btn, r, c);
            cells[r][c] = btn;
        }
    }
    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(topBar);
    mainLayout->addLayout(grid);
    mainLayout->addWidget(statusLabel);
    connect(newGameButton, &QPushButton::clicked, this, &FourInARowWindow::startNewGame);
    startNewGame();
}
std::shared_ptr<bgf::Player<char>> FourInARowWindow::makePlayer(int typeIndex, const QString &name, char symbol) const
{
    const std::string n = name.toStdString();
    if (typeIndex == 1)return std::make_shared<bgf::RandomPlayer<char>>(n, symbol);
    if (typeIndex == 2)return std::make_shared<fourInaRowAIplayer>(n, symbol);
    return std::make_shared<bgf::Player<char>>(n, symbol, bgf::PlayerType::HUMAN);
}
void FourInARowWindow::startNewGame()
{
    ++gameId;
    board = std::make_shared<fourInaRow>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {makePlayer(p1Type->currentIndex(), "Red", 'R'),makePlayer(p2Type->currentIndex(), "Yellow", 'Y')};
    engine = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
    refreshView();
    scheduleAiTurn();
}
void FourInARowWindow::onColumnClicked(int col)
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS)return;
    const bgf::Player<char> &current = engine->get_current_player();
    if (current.get_type() != bgf::PlayerType::HUMAN) return;
    if (engine->submit_move(bgf::Move<char>(0, col, current.get_symbol())))
    {
        refreshView();
        scheduleAiTurn();
    }
}
void FourInARowWindow::scheduleAiTurn()
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (engine->get_current_player().get_type() == bgf::PlayerType::HUMAN) return;
    const int id = gameId;
    QTimer::singleShot(400, this, [this, id]() {
        if (id != gameId)return;
        const bool moved = engine->step_ai();
        refreshView();
        if (moved)scheduleAiTurn();
    });
}
void FourInARowWindow::refreshView()
{
    for (int r = 0; r < ROWS; ++r)
    {
        for (int c = 0; c < COLS; ++c)
        {
            const char ch = board->get_cell(r, c);
            const char *color = (ch == 'R') ? "#e53935" : (ch == 'Y') ? "#fdd835" : "#2b2b2b";
            cells[r][c]->setStyleSheet(QString("background-color: %1; border: 2px solid #1565c0; border-radius: 30px;").arg(color));
        }
    }
    if (engine->get_status() == bgf::GameStatus::IN_PROGRESS)
    {
        const bgf::Player<char> &p = engine->get_current_player();
        statusLabel->setText(QString("Turn: %1").arg(QString::fromStdString(p.get_name())));
    }
    else statusLabel->setText(QString::fromStdString(engine->get_status_message()));
}