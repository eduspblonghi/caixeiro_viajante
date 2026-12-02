/** @file testador.c
 * @brief Programa para início da execução do algoritmo.
 *
 * O teste, que será feito para calcular a nota, será feito com uma versão
 * ampliada deste programa. Esta é uma versão de referência para mostrar como
 * os testes serão executados. Note que podem ser feitas várias execuções em
 * sequência.
 *
 * No EP, espera-se que o aluno implemente uma solução por tentativa e erro
 * (backtracking) para esta variação do Problema do Caixeiro Viajante.
 *
 * \image latex /home/fabio/Documentos/IAA-2021/EP-Hamiltoniano/guloso/Captura2021-09-14.png "Captura de tela do editor online do Mermaid processando o texto de saída do programa"
 * \image latex /home/fabio/Documentos/IAA-2021/EP-Hamiltoniano/guloso/mermaid-diagram-20210914191457.png "grafo gerado com circuito hamiltoniano e completado com arestas geradas aleatoriamente"
 * \image latex /home/fabio/Documentos/IAA-2021/EP-Hamiltoniano/guloso/mermaid-diagram-20210914191644.png "o mesmo grafo, após a execução do algoritmo. Em linha cheia as arestas que fazem parte do circuito hamiltoniano, em pontilhado as arestas que não fazem parte. Neste caso específico, a ordem das arestas e o algoritmo de seleção são tais que o circuito é encontrado"
 *
 * @author Fábio Nakano
 * @date 2021-09-14
 *
 */
#include "ep.h"

#define NV 6
#define NA 30


struct grafo* criaTeste() {
    struct grafo* g=criaGrafo(NV,NA);

    g->A[0+3*0]=0;
    g->A[1+3*0]=1;
    g->A[2+3*0]=3;

    g->A[0+3*1]=0;
    g->A[1+3*1]=2;
    g->A[2+3*1]=4;

    g->A[0+3*2]=0;
    g->A[1+3*2]=3;
    g->A[2+3*2]=5;

    g->A[0+3*3]=0;
    g->A[1+3*3]=4;
    g->A[2+3*3]=6;

    g->A[0+3*4]=0;
    g->A[1+3*4]=5;
    g->A[2+3*4]=7;

    g->A[0+3*5]=1;
    g->A[1+3*5]=2;
    g->A[2+3*5]=5;

    g->A[0+3*6]=1;
    g->A[1+3*6]=3;
    g->A[2+3*6]=4;

    g->A[0+3*7]=1;
    g->A[1+3*7]=4;
    g->A[2+3*7]=7;

    g->A[0+3*8]=1;
    g->A[1+3*8]=5;
    g->A[2+3*8]=6;

    g->A[0+3*9]=2;
    g->A[1+3*9]=3;
    g->A[2+3*9]=3;

    g->A[0+3*10]=2;
    g->A[1+3*10]=4;
    g->A[2+3*10]=4;

    g->A[0+3*11]=2;
    g->A[1+3*11]=5;
    g->A[2+3*11]=8;

    g->A[0+3*12]=3;
    g->A[1+3*12]=4;
    g->A[2+3*12]=5;

    g->A[0+3*13]=3;
    g->A[1+3*13]=5;
    g->A[2+3*13]=6;

    g->A[0+3*14]=4;
    g->A[1+3*14]=5;
    g->A[2+3*14]=4;

    g->A[0+3*15]=1;
    g->A[1+3*15]=0;
    g->A[2+3*15]=3;

    g->A[0+3*16]=2;
    g->A[1+3*16]=0;
    g->A[2+3*16]=4;

    g->A[0+3*17]=3;
    g->A[1+3*17]=0;
    g->A[2+3*17]=5;

    g->A[0+3*18]=4;
    g->A[1+3*18]=0;
    g->A[2+3*18]=6;

    g->A[0+3*19]=5;
    g->A[1+3*19]=0;
    g->A[2+3*19]=7;

    g->A[0+3*20]=2;
    g->A[1+3*20]=1;
    g->A[2+3*20]=5;

    g->A[0+3*21]=3;
    g->A[1+3*21]=1;
    g->A[2+3*21]=4;

    g->A[0+3*22]=4;
    g->A[1+3*22]=1;
    g->A[2+3*22]=7;

    g->A[0+3*23]=5;
    g->A[1+3*23]=1;
    g->A[2+3*23]=6;

    g->A[0+3*24]=3;
    g->A[1+3*24]=2;
    g->A[2+3*24]=3;

    g->A[0+3*25]=4;
    g->A[1+3*25]=2;
    g->A[2+3*25]=4;

    g->A[0+3*26]=5;
    g->A[1+3*26]=2;
    g->A[2+3*26]=8;

    g->A[0+3*27]=4;
    g->A[1+3*27]=3;
    g->A[2+3*27]=5;

    g->A[0+3*28]=5;
    g->A[1+3*28]=3;
    g->A[2+3*28]=6;

    g->A[0+3*29]=5;
    g->A[1+3*29]=4;
    g->A[2+3*29]=4;

    return g;
}


void main (void) {
    struct grafo *G;
    /* Teste 1 */
    G=criaTeste();
    imprimeGrafoMermaid(G, NULL);
    puts (autor());
    if (iniciaEexecuta(G, 0)) {
        puts ("Encontrou solução.");
        imprimeGrafoMermaid(G, G->S);
    } else {
        puts ("Não encontrou solução.");
    }
    termina();
    free (G);
}
