#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include "nivel.h"
#include <QPainter>
#include "Interfaces.h"


/*
 * Funcionalidad
 * - referir raw input
 * - dibujar el current nivel
 * - ser window y setear propiedades
 */
class GameWindow: public QWidget, public windowProperties
{   Q_OBJECT
private:
    Nivel * current;

public:
    GameWindow(Nivel *current):current(current) {
        // Set size & components
        resize(windowX, windowY);
        setFocusPolicy(Qt::StrongFocus);
    }

    //
    void setNivel (Nivel* nivel) {qDebug() << "setting" ;current = nivel;};

    //
    void render () {update();}
    void paintEvent(QPaintEvent *) override {
        QPainter P (this);
        if (current) current->draw(P);
    }

    // Input
    // Key Press React
    void keyPressEvent(QKeyEvent *event) override {emit keyPressed(event);}
    void keyReleaseEvent(QKeyEvent *event) override {emit keyReleased(event);}

    // Mouse Click React
    void mousePressEvent(QMouseEvent *event) override {emit mousePressed(event);}

signals:
    void keyPressed(QKeyEvent *event);
    void keyReleased(QKeyEvent *event);
    void mousePressed(QMouseEvent *event);
};

#endif // GAMEWINDOW_H
