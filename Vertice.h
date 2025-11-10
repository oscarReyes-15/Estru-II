#ifndef VERTICE_H
#define VERTICE_H

#include "Parameters.h"

class Vertice {
public:
    int ID;
    Parameters * param;

    Vertice(): ID(-1) {}
    Vertice(int id, Parameters * p): ID(id), param(p) {}
};

#endif // VERTICE_H
