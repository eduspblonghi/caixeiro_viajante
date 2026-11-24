.SILENT: run ep

run: ep
	./a.out

ep:
	gcc -I. main.c src/objects/grafo.c src/operations/ciclo_euleriano.c
