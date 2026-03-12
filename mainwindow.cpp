#include "mainwindow.h"
//#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QMessageBox>

#include<QPropertyAnimation>
#include<QSequentialAnimationGroup>

#include"Types.h"

#include"WaterPieceWidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    //, ui(new Ui::MainWindow)
{
    //ui->setupUi(this);
    central = new QWidget;
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    QLabel* title = new QLabel("Water Sort Puzzle");
    title->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(title);

    grid = new QGridLayout;

    mainLayout->addLayout(grid);

    statusLabel = new QLabel("Select a bottle");

    statusLabel->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(statusLabel);

    resetButton = new QPushButton("Reset");

    mainLayout->addWidget(resetButton);

    connect(resetButton,&QPushButton::clicked,
            this,&MainWindow::resetGame);

    undoButton = new QPushButton("Undo");

    mainLayout->addWidget(undoButton);

    connect(undoButton,
            &QPushButton::clicked,
            this,
            &MainWindow::undo);

    initGame();


}



// MainWindow::~MainWindow()
// {
//     delete ui;
// }

void MainWindow::initGame()
{
    bottles.clear();
    bottleWidgets.clear();

    selectedIndex = -1;

    int capacity = 4;

    for(int i=0;i<6;i++)
    {        bottles.append(Bottle(capacity));}
    bottles[0].push(0);
    bottles[0].push(1);
    bottles[0].push(2);
    bottles[0].push(0);

    bottles[1].push(1);
    bottles[1].push(2);
    bottles[1].push(0);
    bottles[1].push(1);

    bottles[2].push(2);
    bottles[2].push(0);
    bottles[2].push(1);
    bottles[2].push(2);

    bottles[3]; // 空
    bottles[4]; // 空
    bottles[5]; // 空

    for(int i=0;i<bottles.size();i++)
    {
        BottleWidget* w = new BottleWidget;

        w->setBottle(&bottles[i]);

        w->setIndex(i);

        connect(w,&BottleWidget::clicked,
                this,&MainWindow::onBottleClicked);

        bottleWidgets.append(w);

        grid->addWidget(w,0,i);
    }

    refreshUI();
}

void MainWindow::refreshUI()
{
    for(int i=0;i<bottleWidgets.size();i++)
    {
        bottleWidgets[i]->setBottle(&bottles[i]);

        bottleWidgets[i]->setSelected(i == selectedIndex);
    }
}

void MainWindow::onBottleClicked(int index)
{
    if(selectedIndex == -1)
    {
        selectedIndex = index;

        statusLabel->setText("Source bottle selected");
    }
    else
    {
        if(index == selectedIndex)
        {
            selectedIndex = -1;

            statusLabel->setText("Cancelled");
        }
        else
        {
            history.push(saveState());
            int color =bottles[selectedIndex].topColor();
            int moved = bottles[selectedIndex].peekPourCount(bottles[index]);

            if(moved>0)
            {
                // playPourAnimation(selectedIndex,index,moved,color);
                startPourAnimation(selectedIndex,index,moved,color);
            }

            if(moved == 0)
            {
                history.pop();
                statusLabel->setText("Invalid move");
            }
            else
            {
                statusLabel->setText("Poured!");
            }

            selectedIndex = -1;

            if(checkWin())
            {
                QMessageBox::information(this,"Victory","Congratulations!");
            }
        }
    }

    refreshUI();
}

bool MainWindow::checkWin()
{
    for(auto& b : bottles)
    {
        auto data = b.data();

        if(data.isEmpty())
            continue;

        int c = data[0];

        for(int x : data)
        {
            if(x != c)
                return false;
        }
    }

    return true;
}

void MainWindow::resetGame()
{
    for(auto w : bottleWidgets)
    {
        grid->removeWidget(w);
        delete w;
    }

    bottleWidgets.clear();

    initGame();
}

QVector<QVector<int>> MainWindow::saveState()  //供撤回使用
{
    QVector<QVector<int>> state;

    for(auto& b : bottles)
        state.push_back(b.data());

    return state;
}

void MainWindow::loadState(const QVector<QVector<int> > &state)
{
    for(int i=0;i<bottles.size();i++)
    {
        bottles[i].clear();

        for(int c : state[i])
            bottles[i].push(c);
    }
}

void MainWindow::undo()
{
    if(history.isEmpty())
    {return;}
    auto state = history.pop();
    //QVector<QVector<int>> state = history.pop();


    loadState(state);

    refreshUI();
}


void MainWindow::startPourAnimation(int from, int to, int count, int colorId)
{
    animateOneLayer(from,to,count,colorId);
}

void MainWindow::animateOneLayer(int from, int to, int remain, int colorId)
{

    BottleWidget* src = bottleWidgets[from];
    BottleWidget* dst = bottleWidgets[to];

    QRect r = src->topLayerRect();
    //算起点
    QPoint start = src->mapToGlobal(r.topLeft());
    start = centralWidget()->mapFromGlobal(start);
    //算终点
    QRect targetRect = dst->topLayerRect();

    QPoint end = dst->mapToGlobal(targetRect.topLeft());
    end = centralWidget()->mapFromGlobal(end);
    //画水
    QColor color = colorFromId(colorId);

    color.setAlpha(230);

    WaterPieceWidget* water =new WaterPieceWidget(color,centralWidget());

    water->setGeometry(QRect(start,r.size()));

    water->show();

    //算三个动画的路径
    QPoint lift = start + QPoint(0,-60);

    QPoint move = QPoint(end.x(),lift.y());

    QPoint drop = end;

    //创建三个动画
    QPropertyAnimation* a1 =new QPropertyAnimation(water,"pos");

    a1->setDuration(120);
    a1->setStartValue(start);
    a1->setEndValue(lift);

    QPropertyAnimation* a2 =new QPropertyAnimation(water,"pos");

    a2->setDuration(160);
    a2->setStartValue(lift);
    a2->setEndValue(move);

    QPropertyAnimation* a3 =new QPropertyAnimation(water,"pos");

    a3->setDuration(120);
    a3->setStartValue(move);
    a3->setEndValue(drop);
    a3->setEasingCurve(QEasingCurve::OutBounce);

    //组合动画
    QSequentialAnimationGroup* group =new QSequentialAnimationGroup;

    group->addAnimation(a1);
    group->addAnimation(a2);
    group->addAnimation(a3);

    connect(group,&QPropertyAnimation::finished,[=](){

        water->deleteLater();

        if(remain-1>0)
        {
            animateOneLayer(from,to,remain-1,colorId);
        }
        else
        {
            bottles[from].pourTo(bottles[to]);

            refreshUI();
        }
    });



    group->start();
}
