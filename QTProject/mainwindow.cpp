#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "WordGameWindow.h"
#include "TicTacToe5x5Window.h"
#include "ObstaclesWindow.h"
#include "SUSWindow.h"
#include "FourInARowWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_wordGameButton_clicked()
{
    auto* wordWindow = new WordGameWindow();
    wordWindow->show();
}


void MainWindow::on_TicTacToe5x5_clicked()
{
    auto* game5x5Window = new TicTacToe5x5Window();
    game5x5Window->show();
}


void MainWindow::on_Obstacles6x6_clicked()
{
    auto* obstaclesWindow = new ObstaclesWindow();
    obstaclesWindow->show();
}

void MainWindow::on_susButton_clicked()
{
    auto* susWindow = new SUSWindow();
    susWindow->show();
}

void MainWindow::on_fourInARowButton_clicked()
{
    auto* fourWindow = new FourInARowWindow();
    fourWindow->show();
}

