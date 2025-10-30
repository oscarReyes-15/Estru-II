#ifndef GAMEENGINEWINDOW_H
#define GAMEENGINEWINDOW_H

#include <QWidget>
#include "nivel.h"

class GameEngineWindow : public QWidget, public WindowProperties
{
    Q_OBJECT
private:
    Nivel * current;

public:
    //

    // Constructor
    GameEngineWindow(Nivel * nivel); //

    // Funciones
    void setNivel (Nivel * nivel) {current = nivel;}
    Nivel* getNivel () {return current;}

    // Draw
    void paintEvent(QPaintEvent *) override; // QPainter p(this); ...
    void render () ;

    // Key Press React
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

    // Mouse Click React
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void keyPressed(QKeyEvent *event);
    void keyReleased(QKeyEvent *event);
    void mousePressed(QMouseEvent *event);
};

#endif // GAMEENGINEWINDOW_H
