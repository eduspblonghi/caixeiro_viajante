.SILENT: run ep

run: ep
	./a.out

ep:
	gcc ep.c grafo.c testador.c
