#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ciclo_euleriano.h"

#include <stdlib.h>

int insertSequence(int* sequence, int position, int element) {
    int temp;
    int i;
    for (i=position; sequence[i] != -1; i++) {
        temp = sequence[i];
        sequence[i] = element;
        element = temp;
    }
    sequence[i] = element;
    sequence[i+1] = -1;
}

int* criaCicloEulerianoHierholzer(Grafo* grafo) {
    int qtdArestas = 0;
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++) // O(qtdNós²)
            if (grafo->arestas[i][j] != -1)
                qtdArestas++;
    qtdArestas /= 2;


    int arestas[grafo->qtdNos][grafo->qtdNos];
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++) // O(qtdNós²)
            arestas[i][j] = grafo->arestas[i][j];

    int sequencia[qtdArestas+2];
    sequencia[0] = 0;
    sequencia[1] = -1;

    int vertice = 0;
    int indice = 1;
    while (qtdArestas) {
        int i = 0;
        for (i=0; i<grafo->qtdNos; i++) {
            if (arestas[vertice][i] != -1) { // O(qtdArestas*qtdNós)
                insertSequence(sequencia, indice, i);
                arestas[vertice][i] = -1;
                arestas[i][vertice] = -1;
                vertice = i;
                indice++;
                qtdArestas--;
                break;
            }
        }
        if (i == grafo->qtdNos) {
            indice--;
            vertice = sequencia[indice];
        }
    }

    int size = 0;
    for (int i=0; sequencia[i] != -1; i++) size++; // Size sempre vai ser a quantidade de arestas+1 (+sentinela)

    int* res = (int*)malloc(sizeof(int)*(size+1));
    for (int i=0; i<size; i++) res[i] = sequencia[i]; // O(qtdArestas)
    res[size] = -1;

    return res;
}
