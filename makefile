CC = gcc
CFLAGS = -Wall -Wextra
LDLIBS = -lm
p3: p3.c grafo.o monticulo.o
	$(CC) -o p3 $(CFLAGS) p3.c grafo.o monticulo.o $(LDLIBS)
grafo.o: grafo.c grafo.h
	$(CC) -c $(CFLAGS) grafo.c
monticulo.o: monticulo.c monticulo.h
	$(CC) -c $(CFLAGS) monticulo.c
