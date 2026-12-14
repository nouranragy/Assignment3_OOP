
#pragma once

#include "BoardGame_Framework.h"
#include "Pyramid_XO.h"

#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

#include <array>
#include <memory>
#include <string>

class PyramidWindow : public QWidget {
    Q_OBJECT

public:
    explicit PyramidWindow(QWidget* parent = nullptr);

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();

private:
    void setupUi();
    void startNewGame();
    void refreshBoard();
    void runAiTurnsIfNeeded();

    bool isValidCell(int row, int col) const;

    std::shared_ptr<PyramidBoard> board;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::unique_ptr<bgf::GameEngine<char>> engine;

    std::shared_ptr<bgf::Player<char>> createPlayerFromCombo(
        QComboBox* combo,
        const std::string& name,
        char symbol
        ) const;

    std::array<std::array<QPushButton*, 5>, 3> cells{};

    QComboBox* p1TypeCombo = nullptr;
    QComboBox* p2TypeCombo = nullptr;

    QLabel* movesLabel = nullptr;
    QLabel* statusLabel = nullptr;

    QPushButton* resetButton = nullptr;
};
