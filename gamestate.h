#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "gamewindow.h"
#include "Parameters.h"
#include "Grafo.h"
#include "qdebug.h"
#include "Utility.h"

class GameState:public QObject {
    Q_OBJECT
private:
    //
    Grafo * mapa = nullptr;
    GameWindow *window = nullptr;

    //
    Nivel * current = nullptr;
    UserManager * UM = nullptr;
    int currentVertex = -1;

    //
    User * user = nullptr;
    int idStart;

public:
    GameState() {
        qDebug() << "start state";

        // --- Init User Manager ---
        UM = new UserManager();


        // --- Init mapa Principal ---
        mapa =new Grafo(15);

        // funcion init param
        initMap();

        // --- Connect Functions ---
        connect();

        qDebug() << "Preparando";
        // Show
        window->render();
        window->show();
        qDebug() << "Presentando";
    }

    //
    void loadCurrent (Nivel * nivel) {
        qDebug() << "[loadCurrent]";
        if (current) {
            qDebug() << "[loadCurrent] prev Nivel param ID:" << current->getParam()->ID;
            current->deleteLater(); current = nullptr;

        }

        if (!window) {
            window = new GameWindow(nullptr);
        }

                    current = nivel;
        window->setNivel(current);
        qDebug() << "[loadCurrent] set current Nivel param ID:" << current->getParam()->ID;

        connect();
    }

    // --- Crear el Mapa de Juego ---
    void initMap () {
        // --- 1). init vertices --
        int idHub = idStart = mapa->agregarVertice(new Parameters (12, 16, 12, 0, 0));
        int idCamComb = mapa->agregarVertice(new Parameters (13, 16, 2, 0, 0));
        int idCamUni = mapa->agregarVertice(new Parameters (14, 16, 16, 0, 0));
        int idCave = mapa->agregarVertice(new Parameters (20, 2, 12, 0, 1));

        // --- 2. Init Arcos/Conexiones ---
        mapa->agregarArco(idHub, idCamComb, 0);
        mapa->agregarArco(idCamComb, idHub, 0);

        mapa->agregarArco(idHub, idCamUni, 0);
        mapa->agregarArco(idCamUni, idHub, 0);

        mapa->agregarArco(idHub, idCave, 0);
        mapa->agregarArco(idCave, idHub, 0);

        // --- 3. Pos especificas ---


        // --- 4. show
        mapa->imprimirGrafo();
        goToVertex(idHub, -1);
    }

    // Connect functions
    void connect () {
        // Conecciones de Input
        GameWindow::connect (window, &GameWindow::keyPressed,this, [this](QKeyEvent * event){ current->referInput(event, true); });

        GameWindow::connect (window, &GameWindow::keyReleased, this, [this](QKeyEvent * event){current->referInput(event, false); });

        GameWindow::connect (window, &GameWindow::mousePressed,this, [this](QMouseEvent * event){ current->referInput(event);});

        Nivel::connect (current, &Nivel::triggerRender, window, [this](){window->render();});

        Nivel::connect (current, &Nivel::referLevelChange, this, &GameState::levelChangeRequested);
    }

    //
    void goToVertex(int vID, int source) {
        if (vID < 0 || vID >= mapa->vertices.size()) return;
        currentVertex = vID;

        auto& v = mapa->getVertice(vID); qDebug() << "code de nivel: " << vID;
        Nivel* nivel = new Nivel(v.param, user);

       QPoint portalCell = v.param->pickPortalPos(0, source);
        nivel->setPlayerSpawn(portalCell.x(), portalCell.y());


        nivel->buildPortalsForVertex(*mapa, vID);

        loadCurrent(nivel);
    }

    bool canEnterVertex(int vID) const {
        if (!mapa || currentVertex < 0) return false;

        // Find the edge currentVertex -> dest and read its weight (required points)
        int req = 0;
        for (auto [to, peso] : mapa->getAdjacency(currentVertex)) { // or your accessor
            if (to == vID) { req = peso; break; }
        }
        int pts = user ? user->puntos : 0;
        return pts >= req;
    }

private slots:
    void levelChangeRequested (int ID, int source) {
        if (!mapa || ID < 0 || ID >= mapa->vertices.size()) return;

        if (!canEnterVertex(ID)) {
            // Feedback: overlay or debug
            qDebug() << "Blocked: need"
                     << mapa->getVertice(ID).param->peso
                     << "points.";
            return;
        }

        // Allowed → proceed
        goToVertex(ID, source);
    }


};

#endif // GAMESTATE_H
