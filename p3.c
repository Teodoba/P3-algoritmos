#include <stdio.h>
#include "monticulo.h"
#include "grafo.h"

void imprimirArbol(arista arbol[], int n) {
    int i, pesoTotal = 0;
    for (i = 0; i < n - 1; i++) {
        printf("(%d,%d,%d) ", arbol[i].u, arbol[i].v, arbol[i].peso);
        pesoTotal += arbol[i].peso;
    }
    printf("\npeso: %d\n\n", pesoTotal);
}

void testEjemplos() {
    int n1 = 7, m1 = 12;
    int e1[12][3] = {
        {0,1,1}, {1,2,2}, {3,4,3}, {5,6,3}, {0,3,4}, {1,4,4},
        {3,6,4}, {2,4,5}, {1,3,6}, {2,5,6}, {4,6,7}, {4,5,8}
    };

    int n2 = 5, m2 = 10;
    int e2[10][3] = {
        {0,1,1}, {1,2,2}, {3,4,3}, {0,3,4}, {1,4,5},
        {2,4,5}, {1,3,6}, {0,4,7}, {0,2,8}, {2,3,9}
    };

    matriz mat1 = crearMatriz(n1);
    iniMatrizAristas(mat1, n1, m1, e1);
    listas l1 = matrizAListas(mat1, n1);
    arista arbol1[n1 - 1];
    primListas(l1, n1, m1, arbol1);
    printf("Ejemplo 1\nPrim con listas y montículo:\n");
    imprimirArbol(arbol1, n1);
    liberarListas(l1, n1);
    liberarMatriz(mat1, n1);

    matriz mat2 = crearMatriz(n2);
    iniMatrizAristas(mat2, n2, m2, e2);
    listas l2 = matrizAListas(mat2, n2);
    arista arbol2[n2 - 1];
    primListas(l2, n2, m2, arbol2);
    printf("Ejemplo 2\nPrim con listas y montículo:\n");
    imprimirArbol(arbol2, n2);
    liberarListas(l2, n2);
    liberarMatriz(mat2, n2);
}

int main(){
    testEjemplos();
    return 0;
}