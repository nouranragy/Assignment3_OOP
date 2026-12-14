
#include "XO4x4Window.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFont>

XO4x4Window::XO4x4Window(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowTitle("XO 4x4");

    setupUi();
    startNewGame();

    resize(550, 600);
}

// ==================== Setup UI ====================

void XO4x4Window::setupUi()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Player selection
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

    // Instructions
    QLabel* instructionLabel = new QLabel(
        "Select your piece, then select an adjacent empty cell.",
        this
        );

    instructionLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(instructionLabel);

    // Moves label
    movesLabel = new QLabel(this);
    movesLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(movesLabel);

    // Game board
    QGridLayout* gridLayout = new QGridLayout();

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {

            QPushButton* button = new QPushButton(this);

            button->setFixedSize(75, 75);

            QFont font;
            font.setPointSize(22);
            font.setBold(true);

            button->setFont(font);

            cells[r][c] = button;

            gridLayout->addWidget(button, r, c);

            connect(button, &QPushButton::clicked,
                    this, [this, r, c]() {
                        onCellClicked(r, c);
                    });
        }
    }

    mainLayout->addLayout(gridLayout);

    // Status label
    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    // Reset button
    resetButton = new QPushButton("New Game", this);
    mainLayout->addWidget(resetButton);

    connect(resetButton, &QPushButton::clicked,
            this, &XO4x4Window::onResetClicked);
}

// ==================== Create Players ====================

std::shared_ptr<bgf::Player<char>>
XO4x4Window::createPlayerFromCombo(
    QComboBox* combo,
    const std::string& name,
    char symbol) const
{
    bgf::PlayerType type =
        static_cast<bgf::PlayerType>(
            combo->currentData().toInt()
            );

    switch (type) {

    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(
            name, symbol
            );

    case bgf::PlayerType::AI:
        return std::make_shared<XO4x4MinimaxPlayer>(
            name, symbol
            );

    default:
        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
            );
    }
}

// ==================== Start New Game ====================

void XO4x4Window::startNewGame()
{
    board = std::make_shared<XO4x4Board>();

    players[0] = createPlayerFromCombo(
        p1TypeCombo, "Player X", 'X'
        );

    players[1] = createPlayerFromCombo(
        p2TypeCombo, "Player O", 'O'
        );

    engine = std::make_unique<bgf::GameEngine<char>>(
        board, players
        );

    selectedRow = -1;
    selectedCol = -1;

    refreshBoard();
    runAiTurnsIfNeeded();
}

// ==================== Cell Clicked ====================

void XO4x4Window::onCellClicked(int row, int col)
{
    if (engine->get_status() != bgf::GameStatus::IN_PROGRESS)
        return;

    auto& currentPlayer = engine->get_current_player();

    if (currentPlayer.get_type() != bgf::PlayerType::HUMAN)
        return;

    char symbol = currentPlayer.get_symbol();

    auto matrix = board->get_display_matrix();

    char clickedCell = matrix[row][col];

    // Select a piece
    if (selectedRow == -1) {

        if (clickedCell != symbol)
            return;

        selectedRow = row;
        selectedCol = col;

        refreshBoard();
        return;
    }

    // Select another piece of the same player
    if (clickedCell == symbol) {

        selectedRow = row;
        selectedCol = col;

        refreshBoard();
        return;
    }

    // Cannot move to an occupied cell
    if (clickedCell != ' ')
        return;

    // Move the selected piece
    bgf::Move<char> move(
        row,
        col,
        symbol,
        selectedRow,
        selectedCol
        );

    engine->submit_move(move);

    selectedRow = -1;
    selectedCol = -1;

    refreshBoard();
    runAiTurnsIfNeeded();
}

// ==================== AI Turns ====================

void XO4x4Window::runAiTurnsIfNeeded()
{
    while (
        engine->get_status() == bgf::GameStatus::IN_PROGRESS
        ) {

        auto& currentPlayer = engine->get_current_player();

        if (currentPlayer.get_type() == bgf::PlayerType::HUMAN)
            break;

        engine->step_ai();

        selectedRow = -1;
        selectedCol = -1;

        refreshBoard();
    }
}

// ==================== Refresh Board ====================

void XO4x4Window::refreshBoard()
{
    auto matrix = board->get_display_matrix();

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {

            char value = matrix[r][c];

            if (value == ' ')
                cells[r][c]->setText("");
            else
                cells[r][c]->setText(QString(QChar(value)));

            // Highlight selected piece
            if (r == selectedRow && c == selectedCol) {
                cells[r][c]->setStyleSheet(
                    "background-color: yellow;"
                    );
            }
            else {
                cells[r][c]->setStyleSheet("");
            }
        }
    }

    movesLabel->setText(
        QString("Moves: %1").arg(board->get_n_moves())
        );

    statusLabel->setText(
        QString::fromStdString(engine->get_status_message())
        );

    bool gameOver =
        engine->get_status() != bgf::GameStatus::IN_PROGRESS;

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            cells[r][c]->setEnabled(!gameOver);
        }
    }
}

// ==================== Reset Game ====================

void XO4x4Window::onResetClicked()
{
    startNewGame();
}
