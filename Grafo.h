#ifndef GRAFO_H
#define GRAFO_H

#include "Vertice.h"
#include <vector>
#include <list>
#include <utility>
#include <stdexcept>
#include <QDebug>

class Grafo {
public:
    std::vector<Vertice> vertices;
    std::vector<std::list<std::pair<int,int>>> adjList; // target ID, weight

    Grafo(int maxVertices) {
        vertices.reserve(maxVertices);
        adjList.resize(maxVertices);
    }

    int agregarVertice(Parameters * param) {
        int id = vertices.size();
        vertices.emplace_back(id, param);
        return id;
    }

    void agregarArco(int origenID, int destinoID, int weight = 1) {
        if (origenID < 0 || origenID >= vertices.size() || destinoID < 0 || destinoID >= vertices.size())
            throw std::out_of_range("Invalid vertex ID");

        // Check if already exists
        for (auto& p : adjList[origenID]) {
            if (p.first == destinoID) {
                p.second = weight;
                return;
            }
        }

        adjList[origenID].push_back({destinoID, weight});
    }

    const Vertice& getVertice(int id) const {
        if (id < 0 || id >= vertices.size()) throw std::out_of_range("Invalid vertex ID");
        return vertices[id];
    }

    const std::list<std::pair<int,int>>& getAdjacency(int id) const {
        if (id < 0 || id >= adjList.size()) throw std::out_of_range("Invalid vertex ID");
        return adjList[id];
    }

    void imprimirGrafo() const {
        qDebug() << "=== GRAFO ===";

        for (size_t i = 0; i < vertices.size(); ++i) {
            const Vertice& v = vertices[i];

            if (v.param) {
                qDebug() << "Vertice" << v.ID
                         << "| Peso requerido:" << v.param->peso;
            } else {
                qDebug() << "Vertice" << v.ID << "| (sin parámetros)";
            }

            const auto& conexiones = adjList[i];
            if (conexiones.empty()) {
                qDebug() << "   Sin conexiones.";
            } else {
                for (const auto& par : conexiones) {
                    int destinoID = par.first;
                    int peso = par.second;
                    qDebug() << "   → Conecta con Vertice" << destinoID
                             << "(peso:" << peso << ")";
                }
            }

            qDebug() << "";
        }

        qDebug() << "=============";
    }

    int findVertexByParam(Parameters* param) const {
        for (int i = 0; i < vertices.size(); ++i)
            if (vertices[i].param == param)
                return i;
        return -1;
    }

};

#endif // GRAFO_H
