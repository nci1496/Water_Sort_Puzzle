#ifndef BOTTLE_H
#define BOTTLE_H

#include <QVector>


class Bottle
{
public:
    Bottle(int capacity=4);

    bool isEmpty() const;
    bool isFull() const;

    int topColor() const;

    bool canPourTo(const Bottle& target) const;

    int pourTo(Bottle& target);

    void push(int color);
    int pop();

    const QVector<int>& data() const;

    void clear();

    int peekPourCount(const Bottle&target)const;

private:
    QVector<int> liquids;
    int capacity;

};

#endif // BOTTLE_H
