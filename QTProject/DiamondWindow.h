#ifndef DIAMONDWINDOW_H
#define DIAMONDWINDOW_H

#include <QWidget>
#include <array>
#include <memory>
#include "BoardGame_Framework.h"

class QComboBox;
class QLabel;
class QPushButton;
class DiamondBoard;

class DiamondWindow : public QWidget
{
    Q_OBJECT
public:
    explicit DiamondWindow(QWidget *parent = nullptr);

private slots:
    void startNewGame();
    void onCellClicked(int row, int col);

private:
    void refreshView();
    void scheduleAiTurn();
    std::shared_ptr<bgf::Player<char>> makePlayer(int typeIndex, const QString &name, char symbol) const;

    QComboBox *p1Type;
    QComboBox *p2Type;
    QPushButton *newGameButton;
    QLabel *statusLabel;
    std::array<std::array<QPushButton *, 7>, 7> cells{};
    std::shared_ptr<DiamondBoard> board;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    int gameId = 0;
};

#endif // DIAMONDWINDOW_H
