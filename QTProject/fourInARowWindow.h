#ifndef FOURINAROWWINDOW_H
#define FOURINAROWWINDOW_H
#include <QWidget>
#include <array>
#include <memory>
#include "BoardGame_Framework.h"

class QComboBox;
class QLabel;
class QPushButton;
class fourInaRow;

class FourInARowWindow : public QWidget
{
    Q_OBJECT
    public:
        explicit FourInARowWindow(QWidget *parent = nullptr);
    private slots:
        void startNewGame();
        void onColumnClicked(int col);
    private:
        void refreshView();
        void scheduleAiTurn();
        std::shared_ptr<bgf::Player<char>> makePlayer(int typeIndex, const QString &name, char symbol) const;
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;
    QComboBox *p1Type;
    QComboBox *p2Type;
    QPushButton *newGameButton;
    QLabel *statusLabel;
    std::array<std::array<QPushButton *, COLS>, ROWS> cells{};
    std::shared_ptr<fourInaRow> board;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    int gameId = 0;
};
#endif // FOURINAROWWINDOW_H
