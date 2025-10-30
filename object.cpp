#include "object.h"

Object::Object(int x, int y, QString imageRoute, QString tipo):x(x), y(y), tipo(tipo) {
    // process image and bounds here
    QPixmap pix (imageRoute);
    image = pix;
}

void Object::draw(QPainter & painter) {
    painter.drawPixmap(x, y, objectSize*2, objectSize*2, image);
}
