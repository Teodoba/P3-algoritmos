CC = gcc
CFLAGS = -Wall -Wextra
LDLIBS = -lm

p3: p3.o grafo.o monticulo.o
	$(CC) $(CFLAGS) -o p3 p3.o grafo.o monticulo.o $(LDLIBS)

p3.o: p3.c grafo.h monticulo.h
	$(CC) $(CFLAGS) -c p3.c

grafo.o: grafo.c grafo.h monticulo.h
	$(CC) $(CFLAGS) -c grafo.c

monticulo.o: monticulo.c monticulo.h
	$(CC) $(CFLAGS) -c monticulo.c

clean:
	rm -f p3.o grafo.o monticulo.o p3