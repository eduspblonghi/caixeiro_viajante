#include <stdio.h>
#include <stdlib.h>

#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ajusta_nos_grau_impar.h"
#include "src/headers/operations/arvore_geradora_minima.h"
#include "src/headers/operations/ciclo_euleriano.h"
#include "src/headers/operations/ciclo_hamiltoniano.h"


Grafo* criaCasoExemplo() {
    Grafo* grafo = criaGrafo(6);

    grafo->arestas[0][1] = 1; grafo->qtdCadaAresta[0][1] = 1;
    grafo->arestas[0][2] = 1; grafo->qtdCadaAresta[0][2] = 1;
    grafo->arestas[0][3] = 1; grafo->qtdCadaAresta[0][3] = 1;
    grafo->arestas[0][4] = 1; grafo->qtdCadaAresta[0][4] = 1;
    grafo->arestas[1][0] = 1; grafo->qtdCadaAresta[1][0] = 1;
    grafo->arestas[1][5] = 1; grafo->qtdCadaAresta[1][5] = 1;
    grafo->arestas[2][0] = 1; grafo->qtdCadaAresta[2][0] = 1;
    grafo->arestas[2][5] = 1; grafo->qtdCadaAresta[2][5] = 1;
    grafo->arestas[3][0] = 1; grafo->qtdCadaAresta[3][0] = 1;
    grafo->arestas[3][5] = 1; grafo->qtdCadaAresta[3][5] = 1;
    grafo->arestas[4][0] = 1; grafo->qtdCadaAresta[4][0] = 1;
    grafo->arestas[4][5] = 1; grafo->qtdCadaAresta[4][5] = 1;
    grafo->arestas[5][1] = 1; grafo->qtdCadaAresta[5][1] = 1;
    grafo->arestas[5][2] = 1; grafo->qtdCadaAresta[5][2] = 1;
    grafo->arestas[5][3] = 1; grafo->qtdCadaAresta[5][3] = 1;
    grafo->arestas[5][4] = 1; grafo->qtdCadaAresta[5][4] = 1;

    return grafo;
}

int main() {
    Grafo* grafo = criaCasoExemplo();
    puts("### GRAFO INICIAL ###");
    printGrafoMermaid(grafo);

    Grafo* mst = encontraArvoreGeradoraMinima(grafo);
    puts("### ARVORE GERADORA MINIMA ###");
    printGrafoMermaid(mst);

    Grafo* ajustado = ajustaNosGrauImpar(mst);
    puts("### GRAFO AJUSTADO ###");
    printGrafoMermaid(ajustado);

    int qtdArestas = contaTotalArestas(ajustado);
    int* cicloEuleriano = criaCicloEuleriano(ajustado);

    puts("### CICLO EULERIANO ###");
    for (int i=0; i<qtdArestas+1; i++) printf("%d ", cicloEuleriano[i]);
    printf("\n");
    Grafo* grafoEuleriano = criaGrafoDeCiclo(grafo, cicloEuleriano, qtdArestas+1);
    printGrafoMermaid(grafoEuleriano);

    int* cicloHamiltoniano = criaCicloHamiltoniano(cicloEuleriano, qtdArestas+1);

    puts("### CICLO HAMILTONIANO ###");
    for (int i=0; i<grafo->qtdNos+1; i++) printf("%d ", cicloHamiltoniano[i]);
    printf("\n");
    Grafo* grafoHamiltoniano = criaGrafoDeCiclo(grafo, cicloHamiltoniano, grafo->qtdNos+1);
    printGrafoMermaid(grafoHamiltoniano);

    destroiGrafo(grafo);
    destroiGrafo(mst);
    destroiGrafo(ajustado);
    destroiGrafo(grafoEuleriano);
    destroiGrafo(grafoHamiltoniano);
    free(cicloEuleriano);
    free(cicloHamiltoniano);
}
