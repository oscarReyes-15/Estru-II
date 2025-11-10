#ifndef OBJECT_H
#define OBJECT_H

#include "Interfaces.h"
#include "QPixmap"

class Object: public Drawable, public character, public windowProperties, public Interactable {
public:
    int x, y;
    int worldX, worldY;
    QRect bounds;
    QPixmap image;

    Object (int x, int y): x(x), y(y) {

        worldX = x * objectSize;
        worldY = y* objectSize;

        bounds.setRect(worldX, worldY, objectSize, objectSize);
        image = QPixmap (objectImg);
    }

    void draw (QPainter &painter, int oX = 0, int oY = 0) override {
        painter.drawPixmap(oX, oY, objectSize, objectSize, image);
    }

    void react (QKeyEvent * event) override{}

    void react(QMouseEvent * event) override{}
};

#endif // OBJECT_H
