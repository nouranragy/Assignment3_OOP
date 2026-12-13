#include "WordGameWindow.h"
#include <QChar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <cctype>

WordGameWindow::WordGameWindow(QWidget* parent)
    : QWidget(parent) {
    setAttribute(Qt::WA_DeleteOnClose);
    setupUi();
    startNewGame();
}

void WordGameWindow::setupUi() {
    setWindowTitle("Word Tic-Tac-Toe");
    resize(380 , 460);

    auto* mainLayout= new QVBoxLayout(this);

    auto* playersBar = new QHBoxLayout();
    p1TypeCombo = new QComboBox(this);
    p1TypeCombo->addItem("Human", static_cast<int> (bgf::PlayerType::HUMAN));
    p1TypeCombo->addItem("Random", static_cast<int> (bgf::PlayerType::RANDOM));
    p1TypeCombo->addItem("AI", static_cast<int>  (bgf::PlayerType::AI));

    p2TypeCombo = new QComboBox(this);
    p2TypeCombo->addItem("Human", static_cast<int>(bgf::PlayerType:: HUMAN));
    p2TypeCombo->addItem("Random", static_cast<int>(bgf::PlayerType::RANDOM));
    p2TypeCombo->addItem("AI", static_cast<int>(bgf::PlayerType:: AI));
    p2TypeCombo->setCurrentIndex(2);

    playersBar->addWidget(new QLabel("P1:",this));
    playersBar->addWidget(p1TypeCombo);
    playersBar->addSpacing(12);
    playersBar->addWidget(new QLabel("P2:",this));
    playersBar->addWidget(p2TypeCombo);
    mainLayout->addLayout(playersBar);

    auto* topBar = new QHBoxLayout();
    auto* letterLabel = new QLabel("Letter (A-Z):", this);
    letterInput = new QLineEdit(this);
    letterInput->setMaxLength(1);
    letterInput->setFixedWidth(50);
    letterInput->setAlignment(Qt::AlignCenter);

    resetButton = new QPushButton("New Game", this);
    topBar->addWidget(letterLabel);
    topBar->addWidget(letterInput);
    topBar->addStretch();
    topBar->addWidget(resetButton);
    mainLayout->addLayout(topBar);


    auto* gridLayout = new QGridLayout();
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto* btn = new QPushButton(this);
            btn->setFixedSize(95, 95);
            QFont f = btn->font();
            f.setPointSize(20);
            f.setBold(true);
            btn->setFont(f);
            cells[r][c] = btn;
            gridLayout->addWidget(btn, r, c);

            connect(btn, &QPushButton::clicked, this, [this, r, c]() {
                onCellClicked(r, c);
            });
        }
    }
    mainLayout->addLayout(gridLayout);
    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);
    connect(resetButton, &QPushButton::clicked, this, &WordGameWindow::onResetClicked);
}

std::shared_ptr<bgf::Player<char>> WordGameWindow::createPlayerFromCombo(
    QComboBox* combo, const std::string& name, char symbol) const {
    auto type = static_cast<bgf::PlayerType>(combo->currentData().toInt());
    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<WordMiniMaxPlayer>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

void WordGameWindow::startNewGame() {
    board = std::make_shared<WordBoard>();
    players = {
        createPlayerFromCombo(p1TypeCombo, "Player 1", 'X'),
        createPlayerFromCombo(p2TypeCombo, "Player 2", 'O')
    };
    engine = std::make_unique<bgf::GameEngine<char>>(board, players);

    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            cells[r][c]->setEnabled(true);
        }
    }
    letterInput->clear();

    refreshBoard();
    runAiTurnsIfNeeded();

}

void WordGameWindow::onResetClicked() {
    startNewGame();
}

void WordGameWindow::onCellClicked(int row, int col) {
    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) {
        return;
    }
    if (engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        return;
    }

    QString text = letterInput->text().trimmed();
    if (text.size() != 1) {
        statusLabel->setText("Enter a single letter (A-Z) first.");
        return;
    }

    char ch = text.at(0).toLatin1();
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        statusLabel->setText("Only alphabetic letters (A-Z) are allowed.");
        return;
    }

    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    if (!engine->submit_move(bgf::Move<char>(row, col, ch))) {
        statusLabel->setText("Invalid move. Cell may already be taken.");
        return;
    }

    letterInput->clear();
    refreshBoard();
    runAiTurnsIfNeeded();
}

void WordGameWindow::runAiTurnsIfNeeded() {
    while (engine && engine->get_status() == bgf::GameStatus::IN_PROGRESS && engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if(!engine->step_ai()) {
            break;
        }
        refreshBoard();
    }
}

void WordGameWindow::refreshBoard() {
    if (!board || !engine) {
        return;
    }

    const auto& matrix = board->get_display_matrix();
    for(int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3;++c) {
            char val = matrix[r][c];
            cells[r][c]->setText(val == ' '? QString() : QString(QChar(val)));
        }
    }

    if (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
        statusLabel->setText("Turn: " + QString::fromStdString(engine->get_current_player().get_name()));
    }
    else {
        statusLabel->setText(QString::fromStdString(engine->get_status_message()));
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                cells[r][c]->setEnabled(false);
            }
        }
    }
}