#ifndef PARAMETERS_H
#define PARAMETERS_H

#include "Interfaces.h"
#include <QPixmap>
#include <QQueue>
#include "object.h"

class Parameters : public WindowProperties {
private:
    QPixmap BG;
    QQueue<Object*> Objects;
    int spawnX, spawnY;
    // Questions
    int peso; // Peso del nivel, se alcanza a traves de puntos de personaje

public:
    Parameters(const QString &bg, int x, int y, int peso = 0)
        :BG (bg), spawnX(x), spawnY(y), peso (peso)
    {}

    // Getters
    QPixmap getBG() const {return BG;}
    QQueue<Object*> getObjects() const {return Objects;}
    int getSpawnX() const {return spawnX;}
    int getSpawnY() const {return spawnY;}

    // Setters
    void setBG(const QPixmap &bg) {BG = bg;}
    void setObjects(const QQueue<Object*> &objects) {Objects = objects;}
    void setSpawnX(int x) {spawnX = x;}
    void setSpawnY(int y) {spawnY = y;}
};

#endif // PARAMETERS_H
