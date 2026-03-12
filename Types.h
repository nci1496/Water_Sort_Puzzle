#ifndef TYPES_H
#define TYPES_H
#include<QColor>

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


#endif // TYPES_H
