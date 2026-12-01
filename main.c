#include <stdio.h>
#include <stdlib.h>

#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ajusta_nos_grau_impar.h"
#include "src/headers/operations/arvore_geradora_minima.h"
#include "src/headers/operations/ciclo_euleriano.h"
#include "src/headers/operations/ciclo_hamiltoniano.h"


/*
Grafo Utilizado como Benchmark:
graph TD
    0 ---|41| 1
    1 ---|467| 2
    2 ---|334| 3
    3 ---|500| 4
    4 ---|169| 5
    5 ---|724| 6
    6 ---|478| 7
    7 ---|358| 8
    8 ---|962| 9
    9 ---|464| 0
    5 ---|281| 5
    7 ---|491| 1
    5 ---|827| 2
    6 ---|604| 1
    2 ---|292| 3
    2 ---|716| 1
    8 ---|447| 5
    6 ---|538| 1
    9 ---|667| 2
    9 ---|894| 5

Resultado do grafo na tentativa e erro:
graph TD
    0 ---|41| 1
    1 ---|467| 2
    2 ---|334| 3
    3 ---|500| 4
    4 ---|169| 5
    5 ---|724| 6
    6 ---|478| 7
    7 ---|358| 8
    8 ---|962| 9
    9 ---|464| 0
    5 -.-|281| 5
    7 -.-|491| 1
    5 -.-|827| 2
    6 -.-|604| 1
    2 -.-|292| 3
    2 -.-|716| 1
    8 -.-|447| 5
    6 -.-|538| 1
    9 -.-|667| 2
    9 -.-|894| 5

Soma total (Tentativa e Erro): 4497
Soma total (Aproximativo) : 4508
*/

Grafo* criaCasoExemplo() {
    Grafo* grafo = criaGrafo(10);

    grafo->arestas[0][1] = 41; grafo->qtdCadaAresta[0][1] = 1;
    grafo->arestas[1][0] = 41; grafo->qtdCadaAresta[1][0] = 1;
    grafo->arestas[1][2] = 467; grafo->qtdCadaAresta[1][2] = 1;
    grafo->arestas[2][1] = 467; grafo->qtdCadaAresta[2][1] = 1;
    grafo->arestas[2][3] = 334; grafo->qtdCadaAresta[2][3] = 1;
    grafo->arestas[3][2] = 334; grafo->qtdCadaAresta[3][2] = 1;
    grafo->arestas[3][4] = 500; grafo->qtdCadaAresta[3][4] = 1;
    grafo->arestas[4][3] = 500; grafo->qtdCadaAresta[4][3] = 1;
    grafo->arestas[4][5] = 169; grafo->qtdCadaAresta[4][5] = 1;
    grafo->arestas[5][4] = 169; grafo->qtdCadaAresta[5][4] = 1;
    grafo->arestas[5][6] = 724; grafo->qtdCadaAresta[5][6] = 1;
    grafo->arestas[6][5] = 724; grafo->qtdCadaAresta[6][5] = 1;
    grafo->arestas[6][7] = 478; grafo->qtdCadaAresta[6][7] = 1;
    grafo->arestas[7][6] = 478; grafo->qtdCadaAresta[7][6] = 1;
    grafo->arestas[7][8] = 358; grafo->qtdCadaAresta[7][8] = 1;
    grafo->arestas[8][7] = 358; grafo->qtdCadaAresta[8][7] = 1;
    grafo->arestas[8][9] = 962; grafo->qtdCadaAresta[8][9] = 1;
    grafo->arestas[9][8] = 962; grafo->qtdCadaAresta[9][8] = 1;
    grafo->arestas[9][0] = 464; grafo->qtdCadaAresta[9][0] = 1;
    grafo->arestas[0][9] = 464; grafo->qtdCadaAresta[0][9] = 1;
    grafo->arestas[5][5] = 281; grafo->qtdCadaAresta[5][5] = 1;
    grafo->arestas[5][5] = 281; grafo->qtdCadaAresta[5][5] = 1;
    grafo->arestas[7][1] = 491; grafo->qtdCadaAresta[7][1] = 1;
    grafo->arestas[1][7] = 491; grafo->qtdCadaAresta[1][7] = 1;
    grafo->arestas[5][2] = 827; grafo->qtdCadaAresta[5][2] = 1;
    grafo->arestas[2][5] = 827; grafo->qtdCadaAresta[2][5] = 1;
    grafo->arestas[6][1] = 604; grafo->qtdCadaAresta[6][1] = 1;
    grafo->arestas[1][6] = 604; grafo->qtdCadaAresta[1][6] = 1;
    grafo->arestas[2][3] = 292; grafo->qtdCadaAresta[2][3] = 1;
    grafo->arestas[3][2] = 292; grafo->qtdCadaAresta[3][2] = 1;
    grafo->arestas[2][1] = 716; grafo->qtdCadaAresta[2][1] = 1;
    grafo->arestas[1][2] = 716; grafo->qtdCadaAresta[1][2] = 1;
    grafo->arestas[8][5] = 447; grafo->qtdCadaAresta[8][5] = 1;
    grafo->arestas[5][8] = 447; grafo->qtdCadaAresta[5][8] = 1;
    grafo->arestas[6][1] = 538; grafo->qtdCadaAresta[6][1] = 1;
    grafo->arestas[1][6] = 538; grafo->qtdCadaAresta[1][6] = 1;
    grafo->arestas[9][2] = 667; grafo->qtdCadaAresta[9][2] = 1;
    grafo->arestas[2][9] = 667; grafo->qtdCadaAresta[2][9] = 1;
    grafo->arestas[9][5] = 894; grafo->qtdCadaAresta[9][5] = 1;
    grafo->arestas[5][9] = 894; grafo->qtdCadaAresta[5][9] = 1;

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
