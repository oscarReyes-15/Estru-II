#include "gameenginewindow.h"
#include <QPainter>
#include <QTimer>

GameEngineWindow::GameEngineWindow(Nivel * nivel): current(nivel) {
    setFocusPolicy(Qt::StrongFocus);
    resize(windowX,windowY);
}

void GameEngineWindow::render () {
    update();
}

void GameEngineWindow::paintEvent(QPaintEvent *) {
    QPainter p(this);
    resize (windowX,windowY);

    // Drawing
    current->draw(p);
}

void GameEngineWindow::keyPressEvent(QKeyEvent *event) {
    emit keyPressed(event);
    event->accept();
}

void GameEngineWindow::keyReleaseEvent(QKeyEvent *event) {
    emit keyReleased(event);
    event->accept();
}

void GameEngineWindow::mousePressEvent(QMouseEvent *event) {
    emit mousePressed(event);
    event->accept();
}
