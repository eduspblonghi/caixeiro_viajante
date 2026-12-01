#ifndef GRAFO_H
#define GRAFO_H

typedef struct {
    int** arestas;
    int** qtdCadaAresta;
    int qtdNos;
} Grafo;

Grafo* criaGrafo(int qtdNos);
Grafo* criaCopia(Grafo* grafo);
Grafo* criaGrafoDeCiclo(Grafo* grafoBase, int* ciclo, int tamanhoCiclo);
Grafo* juntaArestasGrafos(Grafo* grafo1, Grafo* grafo2); // deve ser usado na mesma "base", mas com quantidades de arestas diferentes
int calculaPesoTotal(Grafo* grafo);
int contaTotalArestas(Grafo* grafo);
void printGrafoMermaid(Grafo* grafo);
void destroiGrafo(Grafo* grafo);

#endif
