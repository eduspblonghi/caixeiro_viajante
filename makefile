.SILENT: run ep

run: ep
	./a.exe

ep:
	gcc -I. main.c src/objects/grafo.c src/operations/ciclo_euleriano.c src/operations/ciclo_hamiltoniano.c
