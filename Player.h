#ifndef PLAYER_H
#define PLAYER_H

#include "Object.h"

class Player: public Object {
    QVector<int> keysPressed;
public:
    int step = objectSize/10;
    Player (int x, int y): Object(x,y) {
        qDebug() << "player";

        bounds.setRect(worldX, worldY, objectSize, objectSize);
        image = QPixmap (player);
        qDebug() << "player2";
    }

    bool move () {
        int x1 = worldX, y1 = worldY;

        for (int i = 0; i < keysPressed.size(); i++) {
            if (keysPressed[i] == Qt::Key_Shift) step = objectSize;
            else step = objectSize/4;

            if ((keysPressed[i] == Qt::Key_W || keysPressed[i] == Qt::Key_Up) && !windowBoundsUp()) worldY -= step;
            if ((keysPressed[i] == Qt::Key_S || keysPressed[i] == Qt::Key_Down) && !windowBoundsDown()) worldY += step;
            if ((keysPressed[i] == Qt::Key_A || keysPressed[i] == Qt::Key_Left) && !windowBoundsLeft()) worldX -= step;
            if ((keysPressed[i] == Qt::Key_D || keysPressed[i] == Qt::Key_Right) && !windowBoundsRight()) worldX += step;
        }
        x = worldX/100;
        y = worldY/100;

        bounds.setRect(worldX, worldY, objectSize, objectSize);
        return (x1 != x || y1 != y);
    }

    //
    void setKeyPressed (int key) {
        if (!keysPressed.contains(key)) keysPressed.push_back(key);
    }
    void releaseKey(int key) {
        if (keysPressed.contains(key)) keysPressed.removeAll(key);
    }
    void clearKeys() {
        keysPressed.clear();
    }

    //
    void draw (QPainter &painter, int oX = 0, int oY = 0) override {
        painter.drawPixmap(oX, oY, objectSize, objectSize, image);
    }

    //
    bool windowBoundsUp() const{
        return (worldY - step < 0);;
    }
    bool windowBoundsDown() const{
        return (worldY + objectSize + step > mapY);
    }
    bool windowBoundsLeft() const{
        return (worldX - step < 0);
    }
    bool windowBoundsRight() const{
        return (worldX + objectSize + step > mapX);
    }

    int objectBoundsUp(Object* obj) const {
        QRect future(worldX, worldY - step, objectSize, objectSize);
        if (obj->bounds.intersects(future)) return step;  // offset needed to move back
        return 0;
    }
    int objectBoundsDown(Object* obj) const {
        QRect future(worldX, worldY + step, objectSize, objectSize);
        if (obj->bounds.intersects(future)) return -step;
        return 0;
    }
    int objectBoundsLeft(Object* obj) const {
        QRect future(worldX - step, worldY, objectSize, objectSize);
        if (obj->bounds.intersects(future)) return step;
        return 0;
    }
    int objectBoundsRight(Object* obj) const {
        QRect future(worldX + step, worldY, objectSize, objectSize);
        if (obj->bounds.intersects(future)) return -step;
        return 0;
    }

    void inBoundsCheck(const QVector<Object*>& objects) {
        int offsetX = 0;
        int offsetY = 0;

        for (auto* obj : objects) {
            int up    = objectBoundsUp(obj);
            int down  = objectBoundsDown(obj);
            int left  = objectBoundsLeft(obj);
            int right = objectBoundsRight(obj);

            // Vertical
            if (std::abs(up) > std::abs(offsetY)) offsetY = up;
            if (std::abs(down) > std::abs(offsetY)) offsetY = down;

            // Horizontal
            if (std::abs(left) > std::abs(offsetX)) offsetX = left;
            if (std::abs(right) > std::abs(offsetX)) offsetX = right;
        }

        worldX += offsetX;
        worldY += offsetY;
    }

};

#endif // PLAYER_H
