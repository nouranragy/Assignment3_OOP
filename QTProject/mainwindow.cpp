#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "WordGameWindow.h"
#include "TicTacToe5x5Window.h"
#include "ObstaclesWindow.h"
#include "SUSWindow.h"
#include "FourInARowWindow.h"
#include "MisereWindow.h"
#include "DiamondWindow.h"
#include "MemoryWindow.h"
#include "InfinityWindow.h"
#include "PyramidWindow.h"
#include "XO4x4Window.h"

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


void MainWindow::on_misereButton_clicked()
{
    auto* misereWindow = new MisereWindow();
    misereWindow->show();
}


void MainWindow::on_diamondButton_clicked()
{
    auto* diamondWindow = new DiamondWindow();
    diamondWindow->show();
}


void MainWindow::on_memoryButton_clicked()
{
    auto* memoryWindow = new MemoryWindow();
    memoryWindow->show();
}


void MainWindow::on_infinityButton_clicked()
{
    auto* infinityWindow = new InfinityWindow();
    infinityWindow->show();
}
void MainWindow::on_pyramidButton_clicked()
{
    auto* pyramidWindow = new PyramidWindow();
    pyramidWindow->show();
}

void MainWindow::on_xo4x4Button_clicked()
{
    auto* xo4x4Window = new XO4x4Window();
    xo4x4Window->show();
}

