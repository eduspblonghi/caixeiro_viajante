#ifndef GRAFO_H
#define GRAFO_H

typedef struct {
    int** arestas;
    int** matrizQtdArestaIndividual;
    int qtdNos;
} Grafo;

Grafo* criaGrafo(int qtdNos);
void destroiGrafo(Grafo* grafo);
Grafo* criaGrafoDeCiclo(Grafo* grafoBase, int* ciclo, int tamanhoCiclo);

#endif
