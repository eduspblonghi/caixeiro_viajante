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


// dijikstra
void colocaMenorPesoNoInicio(int* filaNos, int* filaPesos, int inicio, int fim) {
    int menorI = inicio;
    int menorVal = filaPesos[menorI];
    for (int i=menorI+1; i<fim; i++) {
        if (menorVal > filaPesos[i]) {
            menorI = i;
            menorVal = filaPesos[i];
        }
    }

    int tempNo = filaNos[inicio];
    int tempPeso = filaPesos[inicio];
    filaNos[inicio] = filaNos[menorI];
    filaPesos[inicio] = filaPesos[menorI];
    filaNos[menorI] = tempNo;
    filaPesos[menorI] = tempPeso;
}

int distanciaMinimaEntreVertices(Grafo* grafo, int a, int b) {
    if (grafo->qtdCadaAresta[a][b] > 0) return grafo->arestas[a][b];
    int inicio=0, fim=1;
    int nosVisitados[grafo->qtdNos];
    int filaNos[grafo->qtdNos*(grafo->qtdNos-1)];
    int filaPesos[grafo->qtdNos*(grafo->qtdNos-1)];

    for (int i=0; i<grafo->qtdNos; i++) nosVisitados[i] = 0;

    filaNos[0] = a;
    filaPesos[0] = 0;

    while (inicio != fim) {
        colocaMenorPesoNoInicio(filaNos, filaPesos, inicio, fim);
        int proximoNo = filaNos[inicio];
        int proximoPeso = filaPesos[inicio];
        inicio++;
        if (nosVisitados[proximoNo]) continue;
        nosVisitados[proximoNo] = 1;
        if (proximoNo == b) return proximoPeso;

        for (int i=0; i<grafo->qtdNos; i++) {
            if (!nosVisitados[i] && grafo->qtdCadaAresta[proximoNo][i] > 0) {
                filaNos[fim] = i;
                filaPesos[fim] = proximoPeso + grafo->arestas[proximoNo][i];
                fim++;
            }
        }
    }

    return -1;
}

Grafo* criaGrafoDeCiclo(Grafo* grafoBase, int* ciclo, int tamanhoCiclo) {
    Grafo* copia = criaCopia(grafoBase);

    for (int i=0; i<copia->qtdNos; i++)
        for (int j=0; j<copia->qtdNos; j++)
            copia->qtdCadaAresta[i][j] = 0;

    for (int i=1; i<tamanhoCiclo; i++) {
        int pesoAresta = distanciaMinimaEntreVertices(grafoBase, ciclo[i-1], ciclo[i]);
        if (copia->arestas[ciclo[i-1]][ciclo[i]] != pesoAresta)
            printf("ARESTA NOVA! (%d -> %d) |%d|\n", ciclo[i-1], ciclo[i], pesoAresta);
        copia->arestas[ciclo[i-1]][ciclo[i]] = pesoAresta;
        copia->arestas[ciclo[i]][ciclo[i-1]] = pesoAresta;
        copia->qtdCadaAresta[ciclo[i-1]][ciclo[i]]++;
        copia->qtdCadaAresta[ciclo[i]][ciclo[i-1]]++;
    }

    return copia;
}


Grafo* juntaArestasGrafos(Grafo* grafo1, Grafo* grafo2) {
    if (grafo1->qtdNos != grafo2->qtdNos) return NULL;
    Grafo* copia = criaCopia(grafo1);
    for (int i=0; i<copia->qtdNos; i++)
        for (int j=0; j<copia->qtdNos; j++)
            copia->qtdCadaAresta[i][j] += grafo2->qtdCadaAresta[i][j];
    return copia;
}


int calculaPesoTotal(Grafo* grafo) {
    int soma=0;
    for (int i=0; i<grafo->qtdNos; i++)
        for (int j=0; j<grafo->qtdNos; j++)
            for (int k=0; k<grafo->qtdCadaAresta[i][j]; k++)
                soma += grafo->arestas[i][j];
    soma /= 2;
    return soma;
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
        for (int j=i; j<grafo->qtdNos; j++) {
            if (grafo->arestas[i][j] == -1) continue;
            else if (grafo->qtdCadaAresta[i][j] == 0)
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
