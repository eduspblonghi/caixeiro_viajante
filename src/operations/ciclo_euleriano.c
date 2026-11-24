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

int* criaCicloEuleriano(Grafo* grafo) {
    int qtdArestas = contaTotalArestas(grafo);
    grafo = criaCopia(grafo);

    int sequencia[qtdArestas+2];
    sequencia[0] = 0;
    sequencia[1] = -1;

    int vertice = 0;
    int indice = 1;
    int qtdArestasRestantes = qtdArestas;
    while (qtdArestasRestantes) {
        int i = 0;
        for (i=0; i<grafo->qtdNos; i++) {
            if (grafo->qtdCadaAresta[vertice][i] != 0) { // O(qtdArestas*qtdNós)
                insertSequence(sequencia, indice, i);
                grafo->qtdCadaAresta[vertice][i]--;
                grafo->qtdCadaAresta[i][vertice]--;
                vertice = i;
                indice++;
                qtdArestasRestantes--;
                break;
            }
        }
        if (i == grafo->qtdNos) {
            indice--;
            vertice = sequencia[indice];
        }
    }

    destroiGrafo(grafo);

    int* res = (int*)malloc(sizeof(int)*(qtdArestas+1));
    for (int i=0; i<qtdArestas+1; i++) res[i] = sequencia[i]; // O(qtdArestas)

    return res;
}
