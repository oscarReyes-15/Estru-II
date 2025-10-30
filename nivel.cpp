#include "nivel.h"
#include <QDebug>
#include <QTimer>

Nivel::Nivel(Parameters *param) {
    this->param = param;
    player = new Player (param->getSpawnX(), param->getSpawnY(), "C:/Users/oscar/Downloads/Descart-removebg-preview.png");

    // Create a timer for continuous movement / updates
    QTimer *levelTimer = new QTimer(this);

    // Connect the timeout to the update function
    connect(levelTimer, &QTimer::timeout, this, [this]() {
        for (auto& obj : this->param->getObjects()) {
            inBoundsCheck(obj);
        }
        if (player->move()) emit render();
    });

    int intervalMs = 45;
    levelTimer->start(intervalMs);
}


// Input processing - key
void Nivel::processInput(QKeyEvent *event, bool pressed) {
    qDebug() << "Key " << (pressed? "pressed" : "released") << "\n";
    // Procesar caminado
    if (pressed) {
        player->setKeyPressed(event->key());
    }else {
        player->releaseKey(event->key());
    }
     // hacer un bounds check antes de moverlo

    // refer a objetos


    //
    event->accept();  // optional: marks event as handled
}

// Input processing - mouse
bool Nivel::processInput(QMouseEvent *event) {
    // TODO: handle mouse input here
    event->accept();  // optional
    return false;     // default: no action performed
}

// Draw
void Nivel::draw(QPainter &painter) {
    // TODO: render game state here
    painter.drawPixmap(0,0, param->windowX, param->windowY, param->getBG());
    for (auto &obj : param->getObjects()) {
        obj->draw(painter);
    }

    player->draw(painter);
}

// Bounds check
void Nivel::inBoundsCheck(Object * obj) {
    if (player->objectBoundsUp(obj)) {player->releaseKey(Qt::Key_W); player->releaseKey(Qt::Key_Up);}
    if (player->objectBoundsDown(obj)) {player->releaseKey(Qt::Key_S); player->releaseKey(Qt::Key_Down);}
    if (player->objectBoundsLeft(obj)) {player->releaseKey(Qt::Key_A); player->releaseKey(Qt::Key_Left);}
    if (player->objectBoundsRight(obj)) {player->releaseKey(Qt::Key_D); player->releaseKey(Qt::Key_Right);}
}
