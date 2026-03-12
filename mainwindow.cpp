#include "mainwindow.h"
//#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QMessageBox>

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
            int moved = bottles[selectedIndex].pourTo(bottles[index]);

            if(moved == 0)
            {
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
