#include "src/headers/objects/grafo.h"

#include <stdio.h>
#include <stdlib.h>


Grafo* criaGrafo(int qtdNos) {
    Grafo* grafo = (Grafo*)malloc(sizeof(Grafo));
    grafo->qtdNos = qtdNos;
    grafo->arestas = (int**)malloc(sizeof(int*)*qtdNos);
    grafo->qtdCadaAresta = (int**)malloc(sizeof(int*)*qtdNos);
    for (int i=0; i<qtdNos; i++) {
        grafo->arestas[i] = (int*)malloc(sizeof(int)*qtdNos);
        grafo->qtdCadaAresta[i] = (int*)malloc(sizeof(int)*qtdNos);
        for (int j=0; j<qtdNos; j++) {
            grafo->arestas[i][j] = -1;
            grafo->qtdCadaAresta[i][j] = 0;
        }
    }
    return grafo;
}


Grafo* criaCopia(Grafo* grafo) {
    Grafo* copia = criaGrafo(grafo->qtdNos);
    for (int i=0; i<grafo->qtdNos; i++) {
        for (int j=0; j<grafo->qtdNos; j++) {
            copia->arestas[i][j] = grafo->arestas[i][j];
            copia->qtdCadaAresta[i][j] = grafo->qtdCadaAresta[i][j];
        }
    }
    return copia;
}


Grafo* criaGrafoDeCiclo(Grafo* grafoBase, int* ciclo, int tamanhoCiclo) {
    Grafo* copia = criaCopia(grafoBase);

    for (int i=0; i<copia->qtdNos; i++)
        for (int j=0; j<copia->qtdNos; j++)
            copia->qtdCadaAresta[i][j] = 0;

    for (int i=1; i<tamanhoCiclo; i++) {
        copia->qtdCadaAresta[ciclo[i-1]][ciclo[i]]++;
        copia->qtdCadaAresta[ciclo[i]][ciclo[i-1]]++;
    }

    return copia;
};


Grafo* juntaArestasGrafos(Grafo* grafo1, Grafo* grafo2) {
    if (grafo1->qtdNos != grafo2->qtdNos) return NULL;
    Grafo* copia = criaCopia(grafo1);
    for (int i=0; i<copia->qtdNos; i++)
        for (int j=0; j<copia->qtdNos; j++)
            copia->qtdCadaAresta[i][j] += grafo2->qtdCadaAresta[i][j];
    return copia;
}


int contaTotalArestas(Grafo* grafo) {
    int soma = 0;
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++)
            soma += grafo->qtdCadaAresta[i][j];
    return soma/2;
}

void printGrafoMermaid(Grafo* grafo) {
    char *arestaNormal="-.-";
    char *arestaDestacada="---";
    printf("Numero de Vertices=%d\n", grafo->qtdNos);
    printf("Numero de Arestas=%d\n", contaTotalArestas(grafo));
    puts("graph TD");
    for (int i=0; i<grafo->qtdNos; i++) {
        for (int j=i+1; j<grafo->qtdNos; j++) {
            if (grafo->qtdCadaAresta[i][j] == 0 && grafo->arestas[i][j] != -1)
                printf("%d %s|%d| %d\n", i, arestaNormal, grafo->arestas[i][j], j);
            else {
                for (int k=0; k<grafo->qtdCadaAresta[i][j]; k++) {
                    printf("%d %s|%d| %d\n", i, arestaDestacada, grafo->arestas[i][j], j);
                }
            }
        }
    }
    puts("\n");
}


void destroiGrafo(Grafo* grafo) {
    for (int i=0; i<grafo->qtdNos; i++) {
        free(grafo->arestas[i]);
        free(grafo->qtdCadaAresta[i]);
    }
    free(grafo->arestas);
    free(grafo->qtdCadaAresta);
    free(grafo);
}
