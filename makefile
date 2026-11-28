CC = gcc
CFLAGS = -Wall -Wextra

p3: p3.c grafo.o monticulo.o
	$(CC) -o p3 $(CFLAGS) p3.c grafo.o monticulo.o
grafo.o: grafo.c grafo.h
	$(CC) -c $(CFLAGS) grafo.c
monticulo.o: monticulo.c monticulo.h
	$(CC) -c $(CFLAGS) monticulo.c
