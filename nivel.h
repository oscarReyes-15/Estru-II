#ifndef NIVEL_H
#define NIVEL_H

#include "Parameters.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QTimer>
#include <QDebug>
#include "Tree.h"
#include "Portal.h"
#include "Grafo.h"

/*
 * Funcionalidad
 * - Recibe y distribuye input
 * - fade al empezar y terminar
 * - chequea bounds
 * - activa reacciones de objetos con bounds e input
 */
class Nivel: public QObject, public windowProperties
{   Q_OBJECT
private:
    bool paused;
    Parameters *Param;
    Player *player;
    User * user;
    bool inputBlocked = false;

public:
    Nivel(Parameters *param, User * user): Param(param), user (user){
        player = Param->player;
        paused=false;
        player->clearKeys ();

        qDebug() << "Nivel";

        // spawning trivial Objects
        // for (auto& tree : Param->generateTrees()) {
        //     Param->objetos.push_back(new Tree(tree.x()/100, tree.y()/100));
        //}


        Param->addRuleta(16, 3);

        for (auto&obj : Param->objetos) {
            if (Ruleta * r = dynamic_cast<Ruleta*>(obj)) {connect(r, &Ruleta::renderRequested, this, &Nivel::triggerRender);}
        }

        qDebug() << "Object count: " << Param->objetos.size();

        // subtle game loop
        QTimer *levelTimer = new QTimer(this);

        // Connect the timeout to the update function
        connect(levelTimer, &QTimer::timeout, this, [this]() {
            if (!paused) {
                inBoundsCheck();
                if (player->move()) emit triggerRender();
            }
        });

        int intervalMs = 60;
        levelTimer->start(intervalMs);
    }

    // Input
    void referInput (QKeyEvent * event, bool pressed) {
        if (!paused || inputBlocked) {
            //qDebug() << "Key " << (pressed? "pressed" : "released") << "\n";
            // Procesar caminado
            if (pressed) {
                player->setKeyPressed(event->key());
            }else {
                player->releaseKey(event->key());
            }
            // refer a objetos
            for (auto& obj : Param->objetos) {
                if (!obj) continue;
                if (!isNear(player->bounds, obj->bounds, 1)) continue;
                if (event->isAutoRepeat() || event->key() != Qt::Key_E) continue;

                if (dynamic_cast<Portal*> (obj) && event->key() != Qt::Key_E) {
                    inputBlocked = true;

                    QTimer::singleShot(300, this, [this]() {
                        inputBlocked = false;
                    });

                }

                obj->react(event);
            }

        }
        //
        event->accept();  // optional: marks event as handled
    }
    void referInput (QMouseEvent * event){
        // TODO: handle mouse input here
        event->accept();  // optional
    }

    bool isNear(const QRect& a, const QRect& b, int tiles) const {
        int pad = tiles * objectSize;
        QRect expanded = a.adjusted(-pad, -pad, pad, pad);
        return expanded.intersects(b);
    }

    // Bounds
    void inBoundsCheck() {
        player->inBoundsCheck(Param->objetos);
    }
    void setPlayerSpawn(int xCell, int yCell) {
        player->worldX = xCell * objectSize;
        player->worldY = yCell * objectSize;
        player->bounds.setRect(player->worldX, player->worldY, objectSize, objectSize);
    }

    // portals
    void buildPortalsForVertex(const Grafo& g, int vID) {
        // delete old portals
        for (auto it = Param->objetos.begin(); it != Param->objetos.end(); ) {
            if (auto* p = dynamic_cast<Portal*>(*it)) {
                delete p;
                it = Param->objetos.erase(it);
            } else {
                ++it;
            }
        }

        // Un portal por arista saliente (la fuente de verdad)
        QSet<int> added; // para evitar duplicados por error
        int i = 0;
        for (auto [to, peso] : g.getAdjacency(vID)) {
            QPoint cell = Param->pickPortalPos(i, to);   // usa custom si existe; si no, slot auto
            auto* p = new Portal(cell.x(), cell.y(), to, vID, user);
            connect(p, &Portal::changeLevel, this, &Nivel::referLevelChange);

            Param->objetos.push_back(p);
            added.insert(to);
            ++i;
        }
        emit triggerRender();
    }

    // Render
    void draw(QPainter &painter) {
        // Player stays centered
        int c1 = centerX - (objectSize / 2);
        int c2 = centerY - (objectSize / 2);

        // Camera offset (world position of what the center of the screen represents)
        int cameraX = player->worldX - c1;
        int cameraY = player->worldY - c2;

        // --- Background ---
        painter.drawPixmap(-cameraX, -cameraY, mapX, mapY, Param->BG);

        // --- Player ---
        painter.drawRect(c1, c2, objectSize, objectSize);  // optional debug
        player->draw(painter, c1, c2);

        // --- Objects ---
        for (auto &obj : Param->objetos) {
            int screenX = obj->worldX - cameraX;
            int screenY = obj->worldY - cameraY;
            obj->draw(painter, screenX, screenY);
        }

        // --- Grid (optional debug) ---
        // for (int i = 0; i < mapX / objectSize; i++) {
        //     for (int j = 0; j < mapY / objectSize; j++) {
        //         int worldX = i * objectSize;
        //         int worldY = j * objectSize;
        //         int screenX = worldX - cameraX;
        //         int screenY = worldY - cameraY;
        //         painter.drawRect(screenX, screenY, objectSize, objectSize);
        //     }
        // }
    }

    void fadeIn ();
    void fadeOut ();

    //
    Parameters *getParam () {return Param;}

signals:
    void triggerRender();
    void referLevelChange (int ID, int source) ;

};

#endif // NIVEL_H
