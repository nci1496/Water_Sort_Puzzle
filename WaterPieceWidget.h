#ifndef WATERPIECEWIDGET_H
#define WATERPIECEWIDGET_H

#include <QWidget>

#include<QColor>

class WaterPieceWidget : public QWidget
{
    Q_OBJECT
public:
    WaterPieceWidget(QColor c,QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    QColor color;


};

#endif // WATERPIECEWIDGET_H
