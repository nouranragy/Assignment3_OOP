#ifndef SUSWINDOW_H
#define SUSWINDOW_H
#include<QWidget>
#include<array>
#include<memory>
#include"BoardGame_Framework.h"

class QComboBox;
class QLabel;
class QPushButton;
class SUSboard;

class SUSWindow : public QWidget
{
    Q_OBJECT
public:
    explicit SUSWindow(QWidget *parent = nullptr);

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
        QLabel *scoreLabel;
        QLabel *statusLabel;
        std::array<std::array<QPushButton *, 3>, 3> cells{};
        std::shared_ptr<SUSboard> board;
        std::unique_ptr<bgf::GameEngine<char>> engine;
        int gameId = 0;
};

#endif // SUSWINDOW_H
