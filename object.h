#ifndef OBJECT_H
#define OBJECT_H

#include <QString>
#include <QPixmap>
#include <QImage>
#include "Interfaces.h"

class Object : public Drawable
{
protected:
    int x, y;
    QPixmap image;
    QString tipo;
public:
    explicit Object(int x, int y, QString imageRoute, QString tipo = "Objeto");

    QPixmap processImage (QString route);
    void draw (QPainter& painter) override;

    int getX() const {return x;}
    int getY() const {return y;}

};

#endif // OBJECT_H
