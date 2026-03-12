#include "Bottle.h"

Bottle::Bottle(int cap)
{
    capacity = cap;
}

bool Bottle::isEmpty() const
{
    return liquids.isEmpty();
}

bool Bottle::isFull() const
{
    return liquids.size() >= capacity;
}

int Bottle::topColor() const
{
    if(liquids.isEmpty()) return -1;
    return liquids.last();
}

void Bottle::push(int color)
{
    liquids.push_back(color);
}

int Bottle::pop()
{
    int c = liquids.last();
    liquids.pop_back();
    return c;
}

const QVector<int>& Bottle::data() const
{
    return liquids;
}

void Bottle::clear()
{
    liquids.clear();
}

int Bottle::peekPourCount(const Bottle &target) const
{
    if(isEmpty()) return 0;
    if(target.isFull()) return 0;

    if(!target.isEmpty() && topColor()!=target.topColor())
        return 0;

    int color = topColor();

    int count=0;

    for(int i=liquids.size()-1;i>=0;i--)
    {
        if(liquids[i]==color)
            count++;
        else
            break;
    }

    int space = target.capacity - target.data().size();

    return qMin(count,space);
}


bool Bottle::canPourTo(const Bottle& target) const
{
    if(isEmpty()) return false;
    if(target.isFull()) return false;

    if(target.isEmpty()) return true;

    return topColor() == target.topColor();
}

int Bottle::pourTo(Bottle& target)
{
    if(!canPourTo(target)) return 0;

    int color = topColor();

    int count = 0;

    for(int i = liquids.size() - 1; i >= 0; i--)
    {
        if(liquids[i] == color)
            count++;
        else
            break;
    }

    int space = target.capacity - target.data().size();

    int move = qMin(count, space);

    for(int i=0;i<move;i++)
    {
        target.push(pop());
    }

    return move;
}
