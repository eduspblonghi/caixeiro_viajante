#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ciclo_euleriano.h"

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
    int vertice = 0;
    int nextVertice = 0;
    while (qtdArestas) {
        for (int i=vertice+1; i<grafo->qtdNos; i++) {
            if (grafo->arestas[vertice][i] != -1) continue;
            if (nextVertice <= vertice) nextVertice = i;
        }
    }
}
