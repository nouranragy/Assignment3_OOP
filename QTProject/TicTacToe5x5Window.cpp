#include "TicTacToe5x5Window.h"
#include <QChar>
#include <QHBoxLayout>
#include <QVBoxLayout>

TicTacToe5x5Window::TicTacToe5x5Window(QWidget* parent)
    : QWidget(parent) {
    setAttribute(Qt::WA_DeleteOnClose);
    setupUi();
    startNewGame();
}

void TicTacToe5x5Window::setupUi() {
    setWindowTitle("5x5 Tic-Tac-Toe");
    resize(440 ,540);

    auto* mainLayout= new QVBoxLayout(this);

    auto* playersBar = new QHBoxLayout();
    p1TypeCombo =new QComboBox(this);
    p1TypeCombo->addItem("Human",  static_cast<int>(bgf::PlayerType::HUMAN));
    p1TypeCombo->addItem("Random", static_cast<int> (bgf::PlayerType::RANDOM));
    p1TypeCombo->addItem("AI", static_cast<int> (bgf::PlayerType::AI));

    p2TypeCombo = new QComboBox(this);
    p2TypeCombo->addItem("Human",   static_cast<int>(bgf::PlayerType::HUMAN));
    p2TypeCombo->addItem("Random",  static_cast<int>(bgf::PlayerType::RANDOM));
    p2TypeCombo->addItem("AI",   static_cast<int>(bgf::PlayerType::AI));
    p2TypeCombo->setCurrentIndex(2);

    playersBar->addWidget(new QLabel("P1 (X):", this));
    playersBar->addWidget(p1TypeCombo);
    playersBar->addSpacing(12);
    playersBar->addWidget(new QLabel("P2 (O):", this));
    playersBar->addWidget(p2TypeCombo);
    mainLayout->addLayout(playersBar);

    auto* topBar = new QHBoxLayout();
    movesLabel = new QLabel("Moves: 0 / 24", this);
    resetButton = new QPushButton("New Game", this);
    topBar->addWidget(movesLabel);
    topBar->addStretch();

    topBar->addWidget(resetButton);
    mainLayout->addLayout(topBar);


    auto* gridLayout = new QGridLayout();
    gridLayout->setSpacing(4);
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            auto* btn = new QPushButton(this);
            btn->setFixedSize(68, 68);
            QFont f = btn->font();
            f.setPointSize(16);
            f.setBold(true);
            btn->setFont(f);
            cells[r][c] = btn;
            gridLayout->addWidget(btn, r, c);

            connect(btn, &QPushButton::clicked, this, [this, r, c]()
            {
                onCellClicked(r, c);
            });
        }
    }
    mainLayout->addLayout(gridLayout);
    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);
    connect(resetButton, &QPushButton::clicked, this, &TicTacToe5x5Window::onResetClicked);
}

    std::shared_ptr<bgf::Player<char>> TicTacToe5x5Window::createPlayerFromCombo(
    QComboBox* combo, const std::string& name, char symbol) const {
    auto type = static_cast<bgf::PlayerType>(combo->currentData().toInt());
    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<TicTacToe5x5MiniMaxPlayer>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

void TicTacToe5x5Window::startNewGame() {
    board = std::make_shared<TicTacToe5x5Board>();
    players = {
        createPlayerFromCombo(p1TypeCombo, "Player 1", 'X'),
        createPlayerFromCombo(p2TypeCombo, "Player 2", 'O')
    };
    engine = std::make_unique<bgf::GameEngine<char>>(board, players);

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            cells[r][c]->setEnabled(true);
        }
    }
    refreshBoard();
    runAiTurnsIfNeeded();

}

void TicTacToe5x5Window::onResetClicked()
{
    startNewGame();
}

void TicTacToe5x5Window::onCellClicked(int row, int col) {
    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) {
        return;
    }
    if (engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        return;
    }

    char sym = engine->get_current_player().get_symbol();
    if (!engine->submit_move(bgf::Move<char>(row, col, sym))) {
        statusLabel->setText("Invalid move. Cell may already be taken.");
        return;
    }
    refreshBoard();
    runAiTurnsIfNeeded();
}

void TicTacToe5x5Window::runAiTurnsIfNeeded() {
    while (engine && engine->get_status() == bgf::GameStatus::IN_PROGRESS && engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if(!engine->step_ai()) {
            break;
        }
        refreshBoard();
    }
}

void TicTacToe5x5Window::refreshBoard() {
    if (!board || !engine) {
        return;
    }

    const auto& matrix = board->get_display_matrix();
    for(int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5;++c) {
            char val = matrix[r][c];
            cells[r][c]->setText(val == ' '? QString() : QString(QChar(val)));
        }
    }

    movesLabel->setText("Moves: " + QString::number(board->get_n_moves()) + " / 24");

    if (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
        statusLabel->setText("Turn: " + QString::fromStdString(engine->get_current_player().get_name()) +
                        " (" + QChar(engine->get_current_player().get_symbol()) + ")"     );
    }
    else {
        int xLines = board->count_lines('X');
        int oLines = board->count_lines('O');
        statusLabel->setText(QString::fromStdString(engine->get_status_message())
                             + " | X: " + QString::number(xLines) + " | O: " + QString::number(oLines) );
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                cells[r][c]->setEnabled(false);
            }
        }
    }
}