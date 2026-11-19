#include "ciclo_euleriano.h"
#include "grafo.h"

#include <string.h>

Grafo* criaCicloEulerianoHierholzer(Grafo* grafo) {
    int qtdArestas = 0;
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++)
            if (grafo->arestas[i][j])
                qtdArestas++;

    int arestas[grafo->qtdNos][grafo->qtdNos];
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++)
            arestas[i][j] = grafo->arestas[i][j];

    int sequencia[grafo->qtdNos];
    while (qtdArestas) {
        for (int i=0; i<grafo->qtdNos; i++) {
            if (grafo->arestas[i][j] != -1) continue;

        }
    }
}
