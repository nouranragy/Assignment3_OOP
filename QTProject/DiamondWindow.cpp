#include "DiamondWindow.h"
#include "Diamond_Game.h"
#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

DiamondWindow::DiamondWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Diamond Tic-Tac-Toe (Line of 4 + Line of 3)");
    setAttribute(Qt::WA_DeleteOnClose);

    p1Type = new QComboBox(this);
    p2Type = new QComboBox(this);
    for (auto *box : {p1Type, p2Type})
        box->addItems({"Human", "Random", "AI"});
    p2Type->setCurrentIndex(2);

    newGameButton = new QPushButton("New Game", this);

    auto *topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel("P1 (X): ", this));
    topBar->addWidget(p1Type);
    topBar->addSpacing(12);
    topBar->addWidget(new QLabel("P2 (O): ", this));
    topBar->addWidget(p2Type);
    topBar->addStretch();
    topBar->addWidget(newGameButton);

    auto *grid = new QGridLayout();
    grid->setSpacing(4);
    for (int r = 0; r < 7; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            auto *btn = new QPushButton(this);
            btn->setFixedSize(58, 58);
            QFont f = btn->font();
            f.setPointSize(20);
            f.setBold(true);
            btn->setFont(f);
            connect(btn, &QPushButton::clicked, this, [this, r, c]() { onCellClicked(r, c); });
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

    connect(newGameButton, &QPushButton::clicked, this, &DiamondWindow::startNewGame);
    startNewGame();
}

std::shared_ptr<bgf::Player<char>> DiamondWindow::makePlayer(int typeIndex, const QString &name, char symbol) const
{
    const std::string n = name.toStdString();
    if (typeIndex == 1) return std::make_shared<bgf::RandomPlayer<char>>(n, symbol);
    if (typeIndex == 2) return std::make_shared<DiamondMinimaxPlayer>(n, symbol);
    return std::make_shared<bgf::Player<char>>(n, symbol, bgf::PlayerType::HUMAN);
}

void DiamondWindow::startNewGame()
{
    ++gameId;
    board = std::make_shared<DiamondBoard>();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        makePlayer(p1Type->currentIndex(), "Player 1", 'X'),
        makePlayer(p2Type->currentIndex(), "Player 2", 'O')
    };
    engine = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
    refreshView();
    scheduleAiTurn();
}

void DiamondWindow::onCellClicked(int row, int col)
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    const bgf::Player<char> &current = engine->get_current_player();
    if (current.get_type() != bgf::PlayerType::HUMAN) return;

    if (engine->submit_move(bgf::Move<char>(row, col, current.get_symbol())))
    {
        refreshView();
        scheduleAiTurn();
    }
}

void DiamondWindow::scheduleAiTurn()
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (engine->get_current_player().get_type() == bgf::PlayerType::HUMAN) return;

    const int id = gameId;
    QTimer::singleShot(400, this, [this, id]()
                       {
                           if (id != gameId) return;
                           const bool moved = engine->step_ai();
                           refreshView();
                           if (moved) scheduleAiTurn();
                       });
}

void DiamondWindow::refreshView()
{
    const auto &matrix = board->get_board_matrix();
    for (int r = 0; r < 7; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            const char ch = matrix[r][c];
            if (ch == '#')
            {
                cells[r][c]->setVisible(false);
            }
            else
            {
                cells[r][c]->setVisible(true);
                cells[r][c]->setText(ch == '.' ? QString() : QString(QChar(ch)));
            }
        }
    }

    if (engine->get_status() == bgf::GameStatus::IN_PROGRESS)
    {
        const bgf::Player<char> &p = engine->get_current_player();
        statusLabel->setText(QString("Turn: %1 (%2)").arg(QString::fromStdString(p.get_name())).arg(QChar(p.get_symbol())));
    }
    else
    {
        statusLabel->setText(QString::fromStdString(engine->get_status_message()));
    }
}