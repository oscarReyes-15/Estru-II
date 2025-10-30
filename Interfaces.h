#ifndef INTERFACES_H
#define INTERFACES_H

#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>

class WindowProperties {
public:
    // Window
    int windowX = 800;
    int windowY = 600;

    // object
    int objectSize = (windowX - windowY)/3;
};

class Drawable: public WindowProperties {
protected:
    virtual void draw (QPainter &painter) = 0;
};

class Interactable {
    virtual void react (QKeyEvent * event) = 0;
    virtual void react (QMouseEvent * event) = 0;
};

class Audible {
    virtual void playAudio () = 0; // param audio
};

#endif // INTERFACES_H
