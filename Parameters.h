#ifndef PARAMETERS_H
#define PARAMETERS_H

#include "Ruleta.h"
#include "Player.h"
#include <cmath>


class Parameters: public windowProperties, public character {
public:
    int peso, numTrees = 0, seed = 22222, spawnx, spawny;
    float ID;
    Player *player;
    QVector<Object*> objetos;
    QPixmap BG;
    QHash<int, QPoint> portalPosByDest;

    Parameters(int ID, int x, int y, int peso, int tipo): ID (ID), peso(peso){
        spawnx=x;spawny=y;
        qDebug() << "Tree count: " << numTrees;
        player = new Player(x , y);
        setBG (tipo);
    }

    void setBG (int tipo) {
        switch (tipo) {
        case 0:
            BG = QPixmap(Grass);
            break;
        case 1:
            BG = QPixmap(Cave);
            break;
        }
    }

    std::vector<QPoint> generateTrees() {
        std::vector<QPoint> trees;

        int gridW = mapX / objectSize;
        int gridH = mapY / objectSize;

        float cx = gridW / 2.0f;
        float cy = gridH / 2.0f;
        float radiusOuter = std::min(gridW, gridH) / 2.0f + 2.0f;
        float radiusInner = radiusOuter - 5.0f;

        // --- Loop top to bottom ---
        for (int gy = -2; gy <= gridH + 2; ++gy) {      // y first → controls draw order
            for (int gx = -2; gx <= gridW + 2; ++gx) {
                float dx = gx - cx;
                float dy = gy - cy;
                float dist = std::sqrt(dx*dx + dy*dy);

                if (dist >= radiusInner && dist <= radiusOuter) {
                    trees.emplace_back(gx * objectSize, gy * objectSize);
                }
            }
        }

        return trees;
    }

    void addRuleta (int x, int y) {
        for (auto* o : objetos)
            if (dynamic_cast<Ruleta*>(o)) return;
        objetos.push_back(new Ruleta(x,y));
    }

    // Fija una posición personalizada para el portal que va a 'dest'
    void setPortalPos(int destVertexID, int cellX, int cellY) {
        portalPosByDest[destVertexID] = QPoint(cellX, cellY);
    }

    // Obtiene una posición para un portal (índice i) y destino 'dest'
    QPoint pickPortalPos(int index, int destVertexID) const {
        // 1) Si hay posición custom para este destino, úsala
        if (portalPosByDest.contains(destVertexID))
            return portalPosByDest[destVertexID];

        // 2) Slots auto por defecto (bordes y esquinas)
        int W = mapX / objectSize;   // ancho en celdas
        int H = mapY / objectSize;   // alto en celdas
        int m = 2;
        static const QVector<QPoint> base = {
            {m, m}, {W-m-1, m}, {m, H-m-1}, {W-m-1, H-m-1},
            {W/2, m}, {W/2, H-m-1}, {m, H/2}, {W-m-1, H/2}
        };
        if (index >= 0 && index < base.size()) return base[index];

        // 3) Fallback: centro
        return QPoint(W/2, H/2);
    }

};

#endif // PARAMETERS_H
