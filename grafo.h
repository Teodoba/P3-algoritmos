#ifndef GRAFO_H
#define GRAFO_H

#include <limits.h>
#include "monticulo.h"

#define INFINITO INT_MAX /* de <limits.h> */

typedef int **matriz;

typedef struct nodo { /* nodo de una lista de adyacencia */
    int vertice;
    int peso;
    struct nodo *sig;
} nodo;

typedef nodo **listas; /* listas[v]: adyacentes de v */

matriz crearMatriz(int);
void liberarMatriz(matriz, int);
void iniMatrizAristas(matriz, int, int, int [][3]);
int iniGrafoDenso(matriz, int);
int iniGrafoDisperso(matriz, int, int);
int iniDenso(matriz, int, int);

listas matrizAListas(matriz, int);
void liberarListas(listas, int);
void primListas(listas, int, int, arista []);

#endif