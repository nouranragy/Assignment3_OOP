#pragma once

#include "BoardGame_Framework.h"
#include "TicTacToe5x5_Game.h"
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <array>
#include <memory>
#include <string>

class TicTacToe5x5Window : public QWidget {
    Q_OBJECT

public:
    explicit TicTacToe5x5Window(QWidget* parent = nullptr );

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();

private:
    void setupUi();
    void startNewGame();
    void refreshBoard();
    void runAiTurnsIfNeeded();

    std::shared_ptr<TicTacToe5x5Board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    std::shared_ptr<bgf::Player<char>> createPlayerFromCombo(QComboBox* combo, const std::string& name, char symbol) const;

    std::array<std::array<QPushButton*, 5>, 5> cells{};
    QComboBox* p1TypeCombo = nullptr;
    QComboBox* p2TypeCombo = nullptr;
    QLabel* movesLabel = nullptr;
    QLineEdit* letterInput = nullptr;
    QLabel* statusLabel = nullptr;
    QPushButton* resetButton = nullptr;
};