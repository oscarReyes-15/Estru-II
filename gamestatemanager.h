#ifndef GAMESTATEMANAGER_H
#define GAMESTATEMANAGER_H

#include "nivel.h"
#include "gameenginewindow.h"
#include <QString>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QObject>

class GameStateManager: public QObject
{
    Q_OBJECT
private:
    // User user;
    Nivel * current;
    GameEngineWindow * GEW;
    // Grafo MapaNiveles;
    QVector<Parameters*> mapa;

public:
    GameStateManager(Nivel * Starter);// conecta a signals
    GameStateManager();// conecta a signals
    ~GameStateManager ();

    void loadNivel (Nivel * nivel) {
        current = nullptr;
        current = nivel;
    }

    void buscarNivel (QString key);
    void referInput(QKeyEvent * event, bool pressed);
    void referInput(QMouseEvent * event);

    // Level management
    void initNiveles ();

    void initSpawn ();
    void initNivel2 ();
};

#endif // GAMESTATEMANAGER_H
