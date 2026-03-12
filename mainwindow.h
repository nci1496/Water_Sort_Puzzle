#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QVector>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>

#include<QStack>

#include "Bottle.h"
#include "BottleWidget.h"

/// 1.管理所有瓶子数据
/// 2.管理所有 BottleWidget
/// 3.记录当前选中的瓶子

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    //~MainWindow();

private slots:

    void onBottleClicked(int index);

    //按键功能函数
    void resetGame();
    void undo();
    QVector<QVector<int>> saveState();    //供撤回使用
    void loadState(const QVector<QVector<int>>&state);

private:

    void initGame();

    void refreshUI();

    bool checkWin();



private:

    QVector<Bottle> bottles;

    QVector<BottleWidget*> bottleWidgets;

    int selectedIndex = -1;

    QWidget* central;

    QGridLayout* grid;

    QLabel* statusLabel;

    //按键
    QPushButton* resetButton;
    QPushButton* undoButton;


    QStack<QVector<QVector<int>>> history;

    void startPourAnimation(int from,int to,int count,int colorId);

    void animateOneLayer(int from,int to,int remain,int colorId);

private:
    //Ui::MainWindow *ui;//直接new出来一个QWidget，不用原本的
};
#endif // MAINWINDOW_H
