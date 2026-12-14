#include "ObstaclesWindow.h"
#include <QChar>
#include <QHBoxLayout>
#include <QVBoxLayout>

ObstaclesWindow::ObstaclesWindow(QWidget* parent)
    : QWidget(parent) {
    setAttribute(Qt::WA_DeleteOnClose);
    setupUi();
    startNewGame();
}

void ObstaclesWindow::setupUi() {
    setWindowTitle("Obstacles Game (6x6)");
    resize(470 , 560);

    auto* mainLayout= new QVBoxLayout(this);

    auto* playersBar = new QHBoxLayout();
    p1TypeCombo =new QComboBox(this);
    p1TypeCombo->addItem("Human", static_cast<int>(bgf::PlayerType::HUMAN));
    p1TypeCombo->addItem("Random", static_cast<int>(bgf::PlayerType::RANDOM));
    p1TypeCombo->addItem("AI", static_cast<int>(bgf::PlayerType::AI));

    p2TypeCombo = new QComboBox(this);
    p2TypeCombo->addItem("Human", static_cast<int>(bgf::PlayerType::HUMAN));
    p2TypeCombo->addItem("Random", static_cast<int>(bgf::PlayerType::RANDOM));
    p2TypeCombo->addItem("AI", static_cast<int>(bgf::PlayerType::AI));

    p2TypeCombo->setCurrentIndex(2);

    playersBar->addWidget(new QLabel("P1 (X):", this));
    playersBar->addWidget(p1TypeCombo);
    playersBar->addSpacing(12);
    playersBar->addWidget(new QLabel("P2 (O):", this));
    playersBar->addWidget(p2TypeCombo);
    mainLayout->addLayout(playersBar);

    auto* topBar = new QHBoxLayout();
    resetButton = new QPushButton("New Game", this);
    topBar->addStretch();
    topBar->addWidget(resetButton);
    mainLayout->addLayout(topBar);


    auto* gridLayout = new QGridLayout();
    gridLayout->setSpacing(4);
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            auto* btn = new QPushButton(this);
            btn->setFixedSize(62, 62);
            QFont f = btn->font();
            f.setPointSize(15);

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
    connect(resetButton, &QPushButton::clicked, this, &ObstaclesWindow::onResetClicked);
}
std::shared_ptr<bgf::Player<char>> ObstaclesWindow::createPlayerFromCombo(
    QComboBox* combo, const std::string& name, char symbol) const {
    auto type = static_cast<bgf::PlayerType>(combo->currentData().toInt());
    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<ObstaclesMinimaxPlayer>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

void ObstaclesWindow::startNewGame() {
    board = std::make_shared<ObstaclesBoard>();
    players = {
        createPlayerFromCombo(p1TypeCombo, "Player 1", 'X'),
        createPlayerFromCombo(p2TypeCombo, "Player 2", 'O')
    };
    engine = std::make_unique<bgf::GameEngine<char>>(board, players);

    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            cells[r][c]->setEnabled(true);
        }
    }
    refreshBoard();
    runAiTurnsIfNeeded();

}

void ObstaclesWindow::onResetClicked() {
    startNewGame();
}

void ObstaclesWindow::onCellClicked(int row, int col) {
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

void ObstaclesWindow::runAiTurnsIfNeeded() {
    while (engine && engine->get_status() == bgf::GameStatus::IN_PROGRESS && engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if(!engine->step_ai()) {
            break;
        }
        refreshBoard();
    }
}

void ObstaclesWindow::refreshBoard() {
    if (!board || !engine) {
        return;
    }

    bool inProgress = (engine->get_status() == bgf::GameStatus::IN_PROGRESS);
    const auto& matrix = board->get_display_matrix();
    for(int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6;++c) {
            char val = matrix[r][c];
            if (val == ObstaclesBoard::BLANK) {
                cells[r][c]->setText(QString());
                cells[r][c]->setEnabled(inProgress);

            }
            else {
                cells[r][c]->setText(QString(QChar(val)));
                cells[r][c]->setEnabled(false);

            }
        }
    }
    if (inProgress) {
        statusLabel->setText("Turn: " + QString::fromStdString(engine->get_current_player().get_name()) +
                             " (" + QChar(engine->get_current_player().get_symbol()) + ") ");
    }
    else {
        statusLabel->setText(QString::fromStdString(engine->get_status_message()));
    }

}