#ifndef PLAYER_H
#define PLAYER_H

#include "object.h"

class Player: public Object
{
    QVector<int> keysPressed;
    int step = abs(windowX - windowY)/10;
public:
    Player(int x, int y, QString imageRoute);

    // func
    bool move();

    // Collisions
    bool windowBoundsUp();
    bool windowBoundsDown();
    bool windowBoundsLeft();
    bool windowBoundsRight();

    bool objectBoundsUp(Object *obj);
    bool objectBoundsDown(Object *obj);
    bool objectBoundsLeft(Object *obj);
    bool objectBoundsRight(Object *obj);


    void setKeyPressed (int key);
    void releaseKey(int key);

    void draw (QPainter & painter) override;
};

#endif // PLAYER_H
