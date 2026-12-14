
#pragma once

#include "BoardGame_Framework.h"
#include "XO4x4.h"

#include <QWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>

#include <array>
#include <memory>
#include <string>

class XO4x4Window : public QWidget {
    Q_OBJECT

public:
    explicit XO4x4Window(QWidget* parent = nullptr);

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();

private:
    void setupUi();
    void startNewGame();
    void refreshBoard();
    void runAiTurnsIfNeeded();

    std::shared_ptr<bgf::Player<char>> createPlayerFromCombo(
        QComboBox* combo,
        const std::string& name,
        char symbol
        ) const;

    std::shared_ptr<XO4x4Board> board;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::unique_ptr<bgf::GameEngine<char>> engine;

    std::array<std::array<QPushButton*, 4>, 4> cells{};

    QComboBox* p1TypeCombo = nullptr;
    QComboBox* p2TypeCombo = nullptr;

    QLabel* movesLabel = nullptr;
    QLabel* statusLabel = nullptr;

    QPushButton* resetButton = nullptr;

    int selectedRow = -1;
    int selectedCol = -1;
};
