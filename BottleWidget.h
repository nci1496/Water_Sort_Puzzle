#ifndef BOTTLEWIDGET_H
#define BOTTLEWIDGET_H

#include <QWidget>
#include "Bottle.h"

class BottleWidget : public QWidget
{
    Q_OBJECT

public:
    static QColor colorFromId(int id)
    {
        switch(id)
        {
        case 0: return Qt::red;
        case 1: return Qt::blue;
        case 2: return Qt::green;
        case 3: return Qt::yellow;
        case 4: return Qt::magenta;
        }

        return Qt::gray;
    }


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
};

#endif // BOTTLEWIDGET_H
