#ifndef BOTTLEWIDGET_H
#define BOTTLEWIDGET_H

#include <QWidget>
#include "Bottle.h"

#include"Types.h"

class BottleWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BottleWidget(QWidget *parent = nullptr);

    void setBottle(Bottle* b);
    void setSelected(bool s);

    int index() const;
    void setIndex(int i);

signals:
    void clicked(int index);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    Bottle* bottle = nullptr;

    bool selected = false;

    int bottleIndex = -1;

    //优化动画
public://主要是Mainwindow要读取它
    QRect topLayerRect()const;

};

#endif // BOTTLEWIDGET_H
