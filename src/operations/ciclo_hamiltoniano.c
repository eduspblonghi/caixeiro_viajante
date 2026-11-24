#include "src/headers/operations/ciclo_hamiltoniano.h"

#include <stdlib.h>

int encontraQtdNosGrafoOriginal(int* cicloEuleriano, int qtdElementos) {
    int qtdElementosCE = 0;
    for (int i=0; i<qtdElementos; i++)
        if (qtdElementosCE < cicloEuleriano[i])
            qtdElementosCE = cicloEuleriano[i];
    qtdElementosCE += 1;
    return qtdElementosCE;
}

int* criaCicloHamiltoniano(int* cicloEuleriano, int qtdElementos) {
    int qtdNos = encontraQtdNosGrafoOriginal(cicloEuleriano, qtdElementos);
    int* cicloHamiltoniano = (int*)malloc(sizeof(int)*(qtdNos+1));
    int noCiclo[qtdNos];

    for (int i=0; i<qtdNos; i++) noCiclo[i] = 0;

    int j = 0;
    for (int i=0; i<qtdElementos; i++) {
        if (noCiclo[cicloEuleriano[i]]) continue;
        noCiclo[cicloEuleriano[i]] = 1;
        cicloHamiltoniano[j] = cicloEuleriano[i];
        j++;
    }
    cicloHamiltoniano[j] = cicloEuleriano[0];
    return cicloHamiltoniano;
}
