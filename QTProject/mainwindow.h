#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_wordGameButton_clicked();

    void on_TicTacToe5x5_clicked();

    void on_Obstacles6x6_clicked();

    void on_susButton_clicked();
    void on_fourInARowButton_clicked();

<<<<<<< HEAD
    void on_misereButton_clicked();

    void on_diamondButton_clicked();

    void on_memoryButton_clicked();

    void on_infinityButton_clicked();

    void on_pyramidButton_clicked();
    void on_xo4x4Button_clicked();

=======
>>>>>>> 26984ff502310e721c7632bf836675f5a64ca5e6
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
