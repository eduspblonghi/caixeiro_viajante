.SILENT: run ep

run: ep
	./a.exe

ep:
	gcc -I. main.c src/objects/grafo.c src/operations/ajusta_nos_grau_impar/arvore_dupla.c src/operations/arvore_geradora_minima.c src/operations/ciclo_euleriano.c src/operations/ciclo_hamiltoniano.c
