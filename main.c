#include "src/headers/objects/grafo.h"
#include "src/headers/operations/arvore_geradora_minima.h"
#include "src/headers/operations/ciclo_euleriano.h"
#include "src/headers/operations/preenche_grafo.h"
#include "src/headers/operations/print_grafo_mermaid.h"

int main() {
    Grafo* grafo = criaGrafo(15);
    preencheGrafo(grafo);
    printGrafoMermaid(grafo);

    Grafo* mst = encontraArvoreGeradoraMinima(grafo);
    Grafo* mstAjustado = ajustaProCicloEuleriano(mst);
    Grafo* cicloEuleriano = criaCicloEulerianoHierholzer(mstAjustado);

    printGrafoMermaid(cicloEuleriano);

    destroiGrafo(grafo);
    destroiGrafo(mst);
    destroiGrafo(mstAjustado);
    destroiGrafo(cicloEuleriano);
}
