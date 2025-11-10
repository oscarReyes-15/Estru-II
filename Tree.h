#ifndef TREE_H
#define TREE_H

#include "Object.h"

class Tree: public Object {
public:
    Tree (int x, int y): Object(x,y) {
        bounds.setRect(worldX + (objectSize), worldY + (objectSize*2), objectSize, objectSize/1.5 );
        image = QPixmap (tree);
    }

    void draw(QPainter & painter, int oX, int oY) override {
        painter.drawPixmap(oX, oY, objectSize*3, objectSize*3, image);
    }

};


#endif // TREE_H
