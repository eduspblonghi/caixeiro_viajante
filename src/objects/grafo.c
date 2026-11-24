#include "src/headers/objects/grafo.h"

#include <stdlib.h>

Grafo* criaGrafo(int qtdNos) {
    Grafo* grafo = (Grafo*)malloc(sizeof(Grafo));
    grafo->qtdNos = qtdNos;
    grafo->arestas = (int**)malloc(sizeof(int*)*qtdNos);
    for (int i=0; i<qtdNos; i++) {
        grafo->arestas[i] = (int*)malloc(sizeof(int)*qtdNos);
        for (int j=0; j<qtdNos; j++)
            grafo->arestas[i][j] = -1;
    }
    return grafo;
}

void destroiGrafo(Grafo* grafo) {
    for (int i=0; i<grafo->qtdNos; i++)
        free(grafo->arestas[i]);
    free(grafo->arestas);
    free(grafo);
}
