#include "WaterPieceWidget.h"

#include<QPainter>

WaterPieceWidget::WaterPieceWidget(QColor c,QWidget *parent)
    : QWidget{parent},color(c)
{}


void WaterPieceWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);

    QLinearGradient g(0,0,0,height());

    g.setColorAt(0,color.lighter(130));
    g.setColorAt(1,color);

    p.setBrush(g);

    p.setPen(Qt::NoPen);

    p.drawRoundedRect(rect(),6,6);
}
