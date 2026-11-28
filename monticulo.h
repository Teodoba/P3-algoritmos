
#ifndef MONTICULO_H
#define MONTICULO_H

typedef struct {
    int u, v, peso;
} arista;

typedef struct {
    int ultimo; /* -1 si el montículo está vacío */
    int tamMax;
    arista *vector;
} monticulo;

//Operaciones monticulo
void inicializarMonticulo(monticulo *, int);
void liberarMonticulo(monticulo *);
int monticuloVacio(monticulo *);
void insertar(arista , monticulo *);
arista eliminarMin(monticulo *);

#endif