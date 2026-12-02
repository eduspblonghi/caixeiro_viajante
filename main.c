#include <stdio.h>
#include <stdlib.h>

#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ajusta_nos_grau_impar.h"
#include "src/headers/operations/arvore_geradora_minima.h"
#include "src/headers/operations/ciclo_euleriano.h"
#include "src/headers/operations/ciclo_hamiltoniano.h"


/*
Grafo Utilizado como Benchmark: (Não direcionado)
graph TD
    0 ---|3| 1
    0 ---|4| 2
    0 ---|5| 3
    0 ---|6| 4
    0 ---|7| 5
    1 ---|5| 2
    1 ---|4| 3
    1 ---|7| 4
    1 ---|6| 5
    2 ---|3| 3
    2 ---|4| 4
    2 ---|8| 5
    3 ---|5| 4
    3 ---|6| 5
    4 ---|4| 5


Grafo resultante na tentativa e erro:
graph TD
    0 ---|3| 1
    1 ---|5| 2
    2 ---|3| 3
    3 ---|5| 4
    4 ---|4| 5
    5 ---|7| 0


Grafo resultante no algoritmo aproximado:
graph TD
    0 ---|3| 1
    0 ---|6| 4
    1 ---|4| 3
    2 ---|3| 3
    2 ---|8| 5
    4 ---|4| 5


Soma total (Tentativa e Erro): 27
Soma total (Aproximativo) : 28
*/

Grafo* criaCasoExemplo() {
    Grafo* grafo = criaGrafo(6);

    grafo->arestas[0][1] = 3; grafo->qtdCadaAresta[0][1] = 1;
    grafo->arestas[1][0] = 3; grafo->qtdCadaAresta[1][0] = 1;
    grafo->arestas[0][2] = 4; grafo->qtdCadaAresta[0][2] = 1;
    grafo->arestas[2][0] = 4; grafo->qtdCadaAresta[2][0] = 1;
    grafo->arestas[0][3] = 5; grafo->qtdCadaAresta[0][3] = 1;
    grafo->arestas[3][0] = 5; grafo->qtdCadaAresta[3][0] = 1;
    grafo->arestas[0][4] = 6; grafo->qtdCadaAresta[0][4] = 1;
    grafo->arestas[4][0] = 6; grafo->qtdCadaAresta[4][0] = 1;
    grafo->arestas[0][5] = 7; grafo->qtdCadaAresta[0][5] = 1;
    grafo->arestas[5][0] = 7; grafo->qtdCadaAresta[5][0] = 1;
    grafo->arestas[1][2] = 5; grafo->qtdCadaAresta[1][2] = 1;
    grafo->arestas[2][1] = 5; grafo->qtdCadaAresta[2][1] = 1;
    grafo->arestas[1][3] = 4; grafo->qtdCadaAresta[1][3] = 1;
    grafo->arestas[3][1] = 4; grafo->qtdCadaAresta[3][1] = 1;
    grafo->arestas[1][4] = 7; grafo->qtdCadaAresta[1][4] = 1;
    grafo->arestas[4][1] = 7; grafo->qtdCadaAresta[4][1] = 1;
    grafo->arestas[1][5] = 6; grafo->qtdCadaAresta[1][5] = 1;
    grafo->arestas[5][1] = 6; grafo->qtdCadaAresta[5][1] = 1;
    grafo->arestas[2][3] = 3; grafo->qtdCadaAresta[2][3] = 1;
    grafo->arestas[3][2] = 3; grafo->qtdCadaAresta[3][2] = 1;
    grafo->arestas[2][4] = 4; grafo->qtdCadaAresta[2][4] = 1;
    grafo->arestas[4][2] = 4; grafo->qtdCadaAresta[4][2] = 1;
    grafo->arestas[2][5] = 8; grafo->qtdCadaAresta[2][5] = 1;
    grafo->arestas[5][2] = 8; grafo->qtdCadaAresta[5][2] = 1;
    grafo->arestas[3][4] = 5; grafo->qtdCadaAresta[3][4] = 1;
    grafo->arestas[4][3] = 5; grafo->qtdCadaAresta[4][3] = 1;
    grafo->arestas[3][5] = 6; grafo->qtdCadaAresta[3][5] = 1;
    grafo->arestas[5][3] = 6; grafo->qtdCadaAresta[5][3] = 1;
    grafo->arestas[4][5] = 4; grafo->qtdCadaAresta[4][5] = 1;
    grafo->arestas[5][4] = 4; grafo->qtdCadaAresta[5][4] = 1;
    grafo->arestas[1][0] = 3; grafo->qtdCadaAresta[1][0] = 1;
    grafo->arestas[0][1] = 3; grafo->qtdCadaAresta[0][1] = 1;
    grafo->arestas[2][0] = 4; grafo->qtdCadaAresta[2][0] = 1;
    grafo->arestas[0][2] = 4; grafo->qtdCadaAresta[0][2] = 1;
    grafo->arestas[3][0] = 5; grafo->qtdCadaAresta[3][0] = 1;
    grafo->arestas[0][3] = 5; grafo->qtdCadaAresta[0][3] = 1;
    grafo->arestas[4][0] = 6; grafo->qtdCadaAresta[4][0] = 1;
    grafo->arestas[0][4] = 6; grafo->qtdCadaAresta[0][4] = 1;
    grafo->arestas[5][0] = 7; grafo->qtdCadaAresta[5][0] = 1;
    grafo->arestas[0][5] = 7; grafo->qtdCadaAresta[0][5] = 1;
    grafo->arestas[2][1] = 5; grafo->qtdCadaAresta[2][1] = 1;
    grafo->arestas[1][2] = 5; grafo->qtdCadaAresta[1][2] = 1;
    grafo->arestas[3][1] = 4; grafo->qtdCadaAresta[3][1] = 1;
    grafo->arestas[1][3] = 4; grafo->qtdCadaAresta[1][3] = 1;
    grafo->arestas[4][1] = 7; grafo->qtdCadaAresta[4][1] = 1;
    grafo->arestas[1][4] = 7; grafo->qtdCadaAresta[1][4] = 1;
    grafo->arestas[5][1] = 6; grafo->qtdCadaAresta[5][1] = 1;
    grafo->arestas[1][5] = 6; grafo->qtdCadaAresta[1][5] = 1;
    grafo->arestas[3][2] = 3; grafo->qtdCadaAresta[3][2] = 1;
    grafo->arestas[2][3] = 3; grafo->qtdCadaAresta[2][3] = 1;
    grafo->arestas[4][2] = 4; grafo->qtdCadaAresta[4][2] = 1;
    grafo->arestas[2][4] = 4; grafo->qtdCadaAresta[2][4] = 1;
    grafo->arestas[5][2] = 8; grafo->qtdCadaAresta[5][2] = 1;
    grafo->arestas[2][5] = 8; grafo->qtdCadaAresta[2][5] = 1;
    grafo->arestas[4][3] = 5; grafo->qtdCadaAresta[4][3] = 1;
    grafo->arestas[3][4] = 5; grafo->qtdCadaAresta[3][4] = 1;
    grafo->arestas[5][3] = 6; grafo->qtdCadaAresta[5][3] = 1;
    grafo->arestas[3][5] = 6; grafo->qtdCadaAresta[3][5] = 1;
    grafo->arestas[5][4] = 4; grafo->qtdCadaAresta[5][4] = 1;
    grafo->arestas[4][5] = 4; grafo->qtdCadaAresta[4][5] = 1;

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

    int soma = calculaPesoTotal(grafoHamiltoniano);
    printf("Peso Total: %i\n", soma);

    destroiGrafo(grafo);
    destroiGrafo(mst);
    destroiGrafo(ajustado);
    destroiGrafo(grafoEuleriano);
    destroiGrafo(grafoHamiltoniano);
    free(cicloEuleriano);
    free(cicloHamiltoniano);
}
