#ifndef NIVEL_H
#define NIVEL_H

#include <QKeyEvent>
#include <QMouseEvent>
#include "Parameters.h"
#include "Interfaces.h"
#include "player.h"

class Nivel: public QObject, public Drawable
{   Q_OBJECT
private:
    Parameters * param;
    Player * player;
public:
    Nivel(Parameters *param);

    // Input processing
    void processInput (QKeyEvent * event, bool pressed);
    bool processInput (QMouseEvent * event);

    void draw (QPainter& painter) override;

    //
    void processWalk (QKeyEvent * event, bool pressed);
    void inBoundsCheck (Object * obj);
    void processObjects (QKeyEvent * event);

signals:
    void render ();
};

#endif // NIVEL_H
