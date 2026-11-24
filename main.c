#include <stdio.h>
#include <stdlib.h>

#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ciclo_euleriano.h"
#include "src/headers/operations/ciclo_hamiltoniano.h"

int main() {
    Grafo* grafo = criaGrafo(6);

    grafo->arestas[0][1] = 1;
    grafo->arestas[0][2] = 1;
    grafo->arestas[0][3] = 1;
    grafo->arestas[0][4] = 1;
    grafo->arestas[1][0] = 1;
    grafo->arestas[1][5] = 1;
    grafo->arestas[2][0] = 1;
    grafo->arestas[2][5] = 1;
    grafo->arestas[3][0] = 1;
    grafo->arestas[3][5] = 1;
    grafo->arestas[4][0] = 1;
    grafo->arestas[4][5] = 1;
    grafo->arestas[5][1] = 1;
    grafo->arestas[5][2] = 1;
    grafo->arestas[5][3] = 1;
    grafo->arestas[5][4] = 1;

    int* cicloEuleriano = criaCicloEuleriano(grafo);
    int size;
    for (size=0; cicloEuleriano[size] != -1; size++) printf("%d ", cicloEuleriano[size]);
    printf("\n");

    int* cicloHamiltoniano = criaCicloHamiltoniano(cicloEuleriano, size);

    for (int j=0; j<grafo->qtdNos+1; j++) printf("%d ", cicloHamiltoniano[j]);
    printf("\n");

    destroiGrafo(grafo);
    free(cicloEuleriano);
}
