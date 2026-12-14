
#include "PyramidWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFont>
#include <QWidget>

PyramidWindow::PyramidWindow(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowTitle("Pyramid Tic-Tac-Toe");

    setupUi();
    startNewGame();

    resize(500, 550);
}

// ==================== Setup UI ====================

void PyramidWindow::setupUi()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QHBoxLayout* playersLayout = new QHBoxLayout();

    p1TypeCombo = new QComboBox(this);
    p2TypeCombo = new QComboBox(this);

    p1TypeCombo->addItem("Human", static_cast<int>(bgf::PlayerType::HUMAN));
    p1TypeCombo->addItem("Random", static_cast<int>(bgf::PlayerType::RANDOM));
    p1TypeCombo->addItem("AI", static_cast<int>(bgf::PlayerType::AI));

    p2TypeCombo->addItem("Human", static_cast<int>(bgf::PlayerType::HUMAN));
    p2TypeCombo->addItem("Random", static_cast<int>(bgf::PlayerType::RANDOM));
    p2TypeCombo->addItem("AI", static_cast<int>(bgf::PlayerType::AI));

    playersLayout->addWidget(new QLabel("Player X:"));
    playersLayout->addWidget(p1TypeCombo);
    playersLayout->addWidget(new QLabel("Player O:"));
    playersLayout->addWidget(p2TypeCombo);

    mainLayout->addLayout(playersLayout);

    movesLabel = new QLabel(this);
    movesLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(movesLabel);

    // Pyramid board
    QGridLayout* gridLayout = new QGridLayout();

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {

            QPushButton* button = new QPushButton(this);
            button->setFixedSize(65, 65);

            QFont font;
            font.setPointSize(20);
            button->setFont(font);

            cells[r][c] = button;

            if (isValidCell(r, c)) {
                gridLayout->addWidget(button, r, c);

                connect(button, &QPushButton::clicked,
                        this, [this, r, c]() {
                            onCellClicked(r, c);
                        });
            }
            else {
                button->setVisible(false);
            }
        }
    }

    mainLayout->addLayout(gridLayout);

    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    resetButton = new QPushButton("New Game", this);
    mainLayout->addWidget(resetButton);

    connect(resetButton, &QPushButton::clicked,
            this, &PyramidWindow::onResetClicked);
}

// ==================== Valid Cells ====================

bool PyramidWindow::isValidCell(int row, int col) const
{
    if (row == 0)
        return col == 2;

    if (row == 1)
        return col >= 1 && col <= 3;

    if (row == 2)
        return true;

    return false;
}

// ==================== Create Players ====================

std::shared_ptr<bgf::Player<char>>
PyramidWindow::createPlayerFromCombo(
    QComboBox* combo,
    const std::string& name,
    char symbol) const
{
    bgf::PlayerType type =
        static_cast<bgf::PlayerType>(combo->currentData().toInt());

    switch (type) {

    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

    case bgf::PlayerType::AI:
        return std::make_shared<PyramidMinimaxPlayer>(name, symbol);

    default:
        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    }
}

// ==================== Start New Game ====================

void PyramidWindow::startNewGame()
{
    board = std::make_shared<PyramidBoard>();

    players[0] = createPlayerFromCombo(p1TypeCombo, "Player X", 'X');
    players[1] = createPlayerFromCombo(p2TypeCombo, "Player O", 'O');

    engine = std::make_unique<bgf::GameEngine<char>>(
        board, players);

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (isValidCell(r, c))
                cells[r][c]->setEnabled(true);
        }
    }

    refreshBoard();
    runAiTurnsIfNeeded();
}

// ==================== Cell Clicked ====================

void PyramidWindow::onCellClicked(int row, int col)
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS)
        return;

    auto currentPlayer = engine->get_current_player();

    if (currentPlayer.get_type() != bgf::PlayerType::HUMAN)
        return;

    char symbol = currentPlayer.get_symbol();

    bgf::Move<char> move(row, col, symbol);

    engine->submit_move(move);

    refreshBoard();
    runAiTurnsIfNeeded();
}

// ==================== AI Turns ====================

void PyramidWindow::runAiTurnsIfNeeded()
{
    while (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {

        auto currentPlayer = engine->get_current_player();

        if (currentPlayer.get_type() == bgf::PlayerType::HUMAN)
            break;

        engine->step_ai();

        refreshBoard();
    }
}

// ==================== Refresh Board ====================

void PyramidWindow::refreshBoard()
{
    auto matrix = board->get_display_matrix();

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {

            if (!isValidCell(r, c))
                continue;

            char value = matrix[r][c];

            if (value == ' ')
                cells[r][c]->setText("");
            else
                cells[r][c]->setText(QString(QChar(value)));
        }
    }

    movesLabel->setText(
        QString("Moves: %1 / 9").arg(board->get_n_moves()));

    statusLabel->setText(
        QString::fromStdString(engine->get_status_message()));

    bool gameOver =
        engine->get_status() != bgf::GameStatus::IN_PROGRESS;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (isValidCell(r, c))
                cells[r][c]->setEnabled(!gameOver);
        }
    }
}

// ==================== Reset Game ====================

void PyramidWindow::onResetClicked()
{
    startNewGame();
}
