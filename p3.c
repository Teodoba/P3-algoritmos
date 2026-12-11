#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>
#include "monticulo.h"
#include "grafo.h"

typedef int (*func_grafo)(matriz, int, int);
typedef double (*func_cota)(int);

void inicializar_semilla(void) {
    srand(time(NULL));
}

double microsegundos(void) {
    struct timeval t;
    if (gettimeofday(&t, NULL) < 0) {
        return 0.0;
    }
    return (t.tv_usec + t.tv_sec * 1000000.0);
}

double cota_sub_disperso(int n) {
    return (double)n;
}

double cota_ajust_disperso(int n) {
    return n * log(n);
}

double cota_sobre_disperso(int n) {
    return (double)n * n;
}

double cota_sub_denso(int n) {
    return pow(n, 1.8);
}

double cota_ajust_denso(int n) {
    return (double)n * n;
}

double cota_sobre_denso(int n) {
    return (double)n * n * log(n);
}

void imprimirArbol(arista arbol[], int n) {
    int i, pesoTotal = 0;
    for (i = 0; i < n - 1; i++) {
        printf("(%d,%d,%d) ", arbol[i].u, arbol[i].v, arbol[i].peso);
        pesoTotal += arbol[i].peso;
    }
    printf("\npeso: %d\n\n", pesoTotal);
}

void testEjemplos(void) {
    int n1 = 7, m1 = 12, n2 = 5, m2 = 10;
    int e1[12][3] = {
        {0,1,1}, {1,2,2}, {3,4,3}, {5,6,3}, {0,3,4}, {1,4,4},
        {3,6,4}, {2,4,5}, {1,3,6}, {2,5,6}, {4,6,7}, {4,5,8}
    };
    int e2[10][3] = {
        {0,1,1}, {1,2,2}, {3,4,3}, {0,3,4}, {1,4,5},
        {2,4,5}, {1,3,6}, {0,4,7}, {0,2,8}, {2,3,9}
    };
    matriz mat1, mat2;
    listas l1, l2;
    arista arbol1[6], arbol2[4];

    mat1 = crearMatriz(n1);
    iniMatrizAristas(mat1, n1, m1, e1);
    l1 = matrizAListas(mat1, n1);
    primListas(l1, n1, m1, arbol1);
    printf("Ejemplo 1\nPrim con listas y montículo:\n");
    imprimirArbol(arbol1, n1);
    liberarListas(l1, n1);
    liberarMatriz(mat1, n1);

    mat2 = crearMatriz(n2);
    iniMatrizAristas(mat2, n2, m2, e2);
    l2 = matrizAListas(mat2, n2);
    primListas(l2, n2, m2, arbol2);
    printf("Ejemplo 2\nPrim con listas y montículo:\n");
    imprimirArbol(arbol2, n2);
    liberarListas(l2, n2);
    liberarMatriz(mat2, n2);
}

void imprimirMonticulo(monticulo m) {
    int i;
    for (i = 0; i <= m.ultimo; i++) {
        printf("%d ", m.vector[i].peso);
    }
    printf("\n");
}

void testInsercion(monticulo *m, arista *datos, int tamMax, int numDatos) {
    int i;
    inicializarMonticulo(m, tamMax);
    for (i = 0; i < numDatos; i++) {
        insertar(datos[i], m);
    }
    printf("Inserción de aristas en montículo:\n");
    imprimirMonticulo(*m);
}

void testBorrado(monticulo *m) {
    arista min;
    printf("Eliminación de las aristas de peso mínimo del montículo:\n");
    while (!monticuloVacio(m)) {
        min = eliminarMin(m);
        printf("(%d, %d, %d)\n", min.u, min.v, min.peso);
        imprimirMonticulo(*m);
    }
}

void testVacio(monticulo *m, int tamMax) {
    inicializarMonticulo(m, tamMax);
    printf("Comprobación de montículo vacío:\n");
    if (monticuloVacio(m)) {
        printf("funcionamiento correcto\n");
    } else {
        printf("funcionamiento incorrecto\n");
    }
    liberarMonticulo(m);
}

void testMonticulo(void) {
    monticulo m, vacio;
    arista datos[7] = {
        {0, 1, 8}, {1, 2, 3}, {2, 3, 5}, {3, 4, 1},
        {0, 4, 3}, {1, 3, 7}, {2, 4, 2}
    };
    testInsercion(&m, datos, 7, 7);
    testBorrado(&m);
    liberarMonticulo(&m);
    testVacio(&vacio, 7);
}

double calcular_tiempo(func_grafo tipoGrafo, int n,
                       int k_disperso, int *prom) {
    int j, k = 1000, numAristas;
    double a, d, t;
    matriz m;
    listas l;
    arista *arbol;

    *prom = 0;
    m = crearMatriz(n);
    numAristas = tipoGrafo(m, n, k_disperso);
    arbol = malloc(sizeof(arista) * (n - 1));
    l = matrizAListas(m, n);
    liberarMatriz(m, n);

    a = microsegundos();
    primListas(l, n, numAristas, arbol);
    d = microsegundos();
    t = d - a;
    if (t < 500) {
        *prom = 1;
        a = microsegundos();
        for (j = 0; j < k; j++) {
            primListas(l, n, numAristas, arbol);
        }
        d = microsegundos();
        t = (d - a) / k;
    }
    liberarListas(l, n);
    free(arbol);
    return t;
}

void medir_prim(func_grafo tipoGrafo, int k_disperso, const char *tit,
                int n_min, int n_max, func_cota f_sub, const char *nom_sub,
                func_cota f_aj, const char *nom_aj,
                func_cota f_sob, const char *nom_sob) {
    int i, rep, prom;
    double t, sub, aj, sob;

    for (rep = 0; rep < 3; rep++) {
        printf("\n%s\n", tit);
        printf("%15s%15s%18s%20s%22s\n",
               "n", "t(n)", nom_sub, nom_aj, nom_sob);
        for (i = n_min; i <= n_max; i *= 2) {
            t = calcular_tiempo(tipoGrafo, i, k_disperso, &prom);
            sub = t / f_sub(i);
            aj  = t / f_aj(i);
            sob = t / f_sob(i);
            if (prom) {
                printf("%5s%10d%15.4f%18.8f%20.8f%22.8f\n",
                       "(*)", i, t, sub, aj, sob);
            } else {
                printf("%15d%15.4f%18.8f%20.8f%22.8f\n",
                       i, t, sub, aj, sob);
            }
        }
    }
}

int main(void) {
    inicializar_semilla();
    testMonticulo();
    testEjemplos();

    medir_prim(iniGrafoDisperso, 4, "Algoritmo de Prim con grafo disperso",
               250, 8000, cota_sub_disperso, "t(n)/n",
               cota_ajust_disperso, "t(n)/(n*log(n))",
               cota_sobre_disperso, "t(n)/n^2");

    medir_prim(iniDenso, 0, "Algoritmo de Prim con grafo denso",
               200, 6400, cota_sub_denso, "t(n)/n^1.8",
               cota_ajust_denso, "t(n)/n^2",
               cota_sobre_denso, "t(n)/(n^2*log(n))");
    return 0;
}