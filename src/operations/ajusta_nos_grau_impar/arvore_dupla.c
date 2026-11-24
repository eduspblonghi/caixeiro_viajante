#include "src/headers/objects/grafo.h"
#include "src/headers/operations/ajusta_nos_grau_impar.h"


Grafo* ajustaNosGrauImpar(Grafo* grafo) {
    return juntaArestasGrafos(grafo, grafo);
}
