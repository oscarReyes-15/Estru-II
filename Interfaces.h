#ifndef INTERFACES_H
#define INTERFACES_H

#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>

class Drawable {
    virtual void draw (QPainter &painter, int oX = 0, int oY = 0) = 0;
};

class Audible {
    QString audios [20];

    virtual void playSound (int opcion) = 0;
    virtual void playSong (int opcion) = 0;
};

class Interactable {
    virtual void react (QKeyEvent * event) = 0;
    virtual void react (QMouseEvent * event) = 0;
};

class character {
protected:
    // Players
    QString player = "C:/Users/oscar/Downloads/Images/Descart-removebg-preview.png";

    // NPC
    QString descartes = "C:/Users/oscar/Downloads/Images/Descart-removebg-preview.png";

    // Objetos
    QString objectImg = "C:/Users/oscar/Downloads/Images/Tree2.png";
    QString tree = "C:/Users/oscar/Downloads/Images/Tree1.png";
    QString Grass = "C:/Users/oscar/Downloads/Images/Ground.png";
    QString Ground = "C:/Users/oscar/Downloads/Images/Ground2.png";
    QString Cave = "C:/Users/oscar/Downloads/Images/cave.jpg";

    // Objetos Particulares
    QString portalImg = "C:/Users/oscar/Downloads/Images/RockPortal.png";
};

class windowProperties {
public:
    // Map & Window
    int windowX = 800, windowY = 600;
    int mapX = windowX*4, mapY = windowY*4;

    // Center
    int centerX = windowX/2 , centerY = windowY/2;
    int mapCenterX = mapX/2, mapCenterY = mapY/2;

    // Object Size
    int objectSize = (windowX+windowY)/15;
};

class RouletteProperties {

};

#endif // INTERFACES_H
