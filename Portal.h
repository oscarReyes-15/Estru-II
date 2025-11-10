#ifndef PORTAL_H
#define PORTAL_H

#include "Object.h"
#include "Utility.h"
#include "QObject"

/*
 * Funcionalidad
 * - Activa cambio de nivel (segun puntaje de usuario)
 * - Guarda destinoID
 *
 * + Param nivel destinoID
 * + Puntero a GameState
 * + Puntero a user para puntaje
 */

class Portal: public QObject, public Object {
    Q_OBJECT
private:
    int destinoID, source;
    User * user;
public:
    Portal (int x, int y, int destinoID, int source, User * user):
        Object(x,y), destinoID (destinoID), source(source),user(user)
    {
        image = QPixmap (portalImg);
    }

    void react (QKeyEvent * event) override {
        if (event->type() == QEvent::KeyPress && event->key() == Qt::Key_E) emit changeLevel(destinoID, source);
        qDebug() << "[Portal React] E pressed. Destination ID:" << destinoID;
        event->accept();
    }

    void react (QMouseEvent * event) override {event->accept();}

signals:
    void changeLevel (int ID, int source);
};

#endif // PORTAL_H
