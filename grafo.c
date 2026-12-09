#include "grafo.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define PESO_MAX 1000

matriz crearMatriz(int n) {
    int i;
    matriz aux;
    if ((aux = malloc(n * sizeof(int *))) == NULL) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        if ((aux[i] = malloc(n * sizeof(int))) == NULL) {
            return NULL;
        }
    }
    return aux;
}

void liberarMatriz(matriz m, int n) {
    int i;
    for (i = 0; i < n; i++) {
        free(m[i]);
    }
    free(m);
}

void iniMatrizAristas(matriz m, int n, int numAristas, int aristas[][3]) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            m[i][j] = (i == j) ? 0 : INFINITO;
        }
    }
    for (i = 0; i < numAristas; i++) {
        m[aristas[i][0]][aristas[i][1]] = aristas[i][2];
        m[aristas[i][1]][aristas[i][0]] = aristas[i][2];
    }
}

int iniGrafoDenso(matriz m, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        m[i][i] = 0;
        for (j = i + 1; j < n; j++) {
            m[i][j] = m[j][i] = rand() % PESO_MAX + 1;
        }
    }
    return n * (n - 1) / 2;
}

int iniGrafoDisperso(matriz m, int n, int k) {
    int i, j, u, v, numAristas = 0, maxAristas = n * (n - 1) / 2;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            m[i][j] = (i == j) ? 0 : INFINITO;
        }
    }
    for (v = 1; v < n; v++) {
        u = rand() % v;
        m[u][v] = m[v][u] = rand() % PESO_MAX + 1;
        numAristas++;
    }
    if (k * n < maxAristas) {
        maxAristas = k * n;
    }
    while (numAristas < maxAristas) {
        u = rand() % n;
        v = rand() % n;
        if (u != v && m[u][v] == INFINITO) {
            m[u][v] = m[v][u] = rand() % PESO_MAX + 1;
            numAristas++;
        }
    }
    return numAristas;
}

int iniDenso(matriz m, int n, int k) {
    (void)k;
    return iniGrafoDenso(m, n);
}

listas matrizAListas(matriz m, int n) {
    listas l;
    nodo *nuevo;
    int i, j;
    if ((l = malloc(n * sizeof(nodo *))) == NULL) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        l[i] = NULL;
        for (j = 0; j < n; j++) {
            if (i != j && m[i][j] != INFINITO) {
                if ((nuevo = malloc(sizeof(nodo))) == NULL) {
                    liberarListas(l, i + 1);
                    return NULL;
                }
                nuevo->vertice = j;
                nuevo->peso = m[i][j];
                nuevo->sig = l[i];
                l[i] = nuevo;
            }
        }
    }
    return l;
}

void liberarListas(listas l, int n) {
    int i;
    nodo *aux;
    for (i = 0; i < n; i++) {
        while (l[i] != NULL) {
            aux = l[i];
            l[i] = l[i]->sig;
            free(aux);
        }
    }
    free(l);
}

void primListas(listas l, int n, int numAristas, arista arbol[]) {
    int i, temp, cont = 0;
    bool *enB = malloc(n * sizeof(bool));
    nodo *aux;
    monticulo m;
    arista a;

    inicializarMonticulo(&m, numAristas);
    for (i = 1; i < n; i++) {
        enB[i] = false;
    }
    enB[0] = true;
    for (aux = l[0]; aux != NULL; aux = aux->sig) {
        a.u = 0;
        a.v = aux->vertice;
        a.peso = aux->peso;
        insertar(a, &m);
    }
    while (cont < n - 1) {
        a = eliminarMin(&m);
        if (!enB[a.v]) {
            temp = a.v;
            enB[a.v] = true;
            arbol[cont++] = a;
            for (aux = l[temp]; aux != NULL; aux = aux->sig) {
                if (!enB[aux->vertice]) {
                    a.u = temp;
                    a.v = aux->vertice;
                    a.peso = aux->peso;
                    insertar(a, &m);
                }
            }
        }
    }
    liberarMonticulo(&m);
    free(enB);
}