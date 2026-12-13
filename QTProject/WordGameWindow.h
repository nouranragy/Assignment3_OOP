#pragma once

#include "BoardGame_Framework.h"
#include "Word_Game.h"
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <array>
#include <memory>
#include <QComboBox>
#include <string>

class WordGameWindow : public QWidget {
    Q_OBJECT

public:
    explicit WordGameWindow(QWidget* parent = nullptr );

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();

private:
    void setupUi();
    void startNewGame();
    void refreshBoard();
    void runAiTurnsIfNeeded();

    std::shared_ptr<WordBoard> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    std::shared_ptr<bgf::Player<char>> createPlayerFromCombo(QComboBox* combo, const std::string& name, char symbol) const;

    std::array<std::array<QPushButton*, 3>, 3> cells{};
    QComboBox* p1TypeCombo = nullptr;
    QComboBox* p2TypeCombo = nullptr;
    QLineEdit* letterInput = nullptr;
    QLabel* statusLabel = nullptr;
    QPushButton* resetButton = nullptr;
};





