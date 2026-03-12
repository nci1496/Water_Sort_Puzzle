#include "BottleWidget.h"
#include <QPainter>
#include <QMouseEvent>

BottleWidget::BottleWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(80,200);
}

void BottleWidget::setBottle(Bottle* b)
{
    bottle = b;
    update();
}

void BottleWidget::setSelected(bool s)
{
    selected = s;
    update();
}

int BottleWidget::index() const
{
    return bottleIndex;
}

void BottleWidget::setIndex(int i)
{
    bottleIndex = i;
}
void BottleWidget::mousePressEvent(QMouseEvent *)
{
    emit clicked(bottleIndex);
}

QRect BottleWidget::topLayerRect() const
{
    if(!bottle){return QRect();}

    int capacity=4;

    QRect rect =this->rect().adjusted(10,10,-10,-10);
    int layerHeight=rect.height()/capacity;
    int level = bottle->data().size()-1;
    if(level<0){level=0;}

    QRect r(rect.left()+2,rect.bottom()-(level+1)*layerHeight,rect.width()-4,layerHeight);
    return r;
}

void BottleWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);
    QRect rect = this->rect().adjusted(10,10,-10,-10);

    QPen pen(Qt::black,3);

    if(selected)
        pen.setColor(Qt::yellow);

    p.setPen(pen);

    p.drawRoundedRect(rect,20,20);
    if(!bottle) return;

    auto data = bottle->data();

    int capacity = 4;

    int layerHeight = rect.height() / capacity;
    for(int i=0;i<data.size();i++)
    {
        int color = data[i];

        QRect layerRect(
            rect.left()+2,
            rect.bottom()-(i+1)*layerHeight,
            rect.width()-4,
            layerHeight
            );

        p.fillRect(layerRect,colorFromId(color));
    }
}
