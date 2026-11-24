#include "src/headers/objects/grafo.h"
#include "src/headers/operations/arvore_geradora_minima.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

static int minKey(const int key[], const bool mstSet[], int qtdNos) {
    int min = INT_MAX;
    int min_index = -1;

    for (int v = 0; v < qtdNos; v++) {
        if (!mstSet[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

Grafo* encontraArvoreGeradoraMinima(Grafo* grafo) {
    if (grafo == NULL) return NULL;

    int qtdNos = grafo->qtdNos;
    Grafo* mst = criaGrafo(qtdNos);
    if (qtdNos <= 1) return mst;

    int* parent = (int*)malloc(sizeof(int) * qtdNos);
    int* key = (int*)malloc(sizeof(int) * qtdNos);
    bool* mstSet = (bool*)malloc(sizeof(bool) * qtdNos);

    for (int i = 0; i < qtdNos; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < qtdNos - 1; count++) {
        int u = minKey(key, mstSet, qtdNos);
        if (u == -1) break;

        mstSet[u] = true;

        for (int v = 0; v < qtdNos; v++) {
            int peso = grafo->arestas[u][v];
            if (peso != -1 && !mstSet[v] && peso < key[v]) {
                parent[v] = u;
                key[v] = peso;
            }
        }
    }

    for (int v = 1; v < qtdNos; v++) {
        int u = parent[v];
        if (u != -1) {
            int peso = grafo->arestas[u][v];
            mst->arestas[u][v] = peso;
            mst->arestas[v][u] = peso;
            mst->matrizQtdArestaIndividual[u][v] = 1;
            mst->matrizQtdArestaIndividual[v][u] = 1;
        }
    }

    free(parent);
    free(key);
    free(mstSet);

    return mst;
}
