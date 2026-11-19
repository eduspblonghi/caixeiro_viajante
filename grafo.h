#ifndef GRAFO_H
#define GRAFO_H

typedef struct {
    int** arestas;
    int qtdNos;
} Grafo;

Grafo* criaGrafo(int qtdNos);
void destroiGrafo(Grafo* grafo);

#endif
