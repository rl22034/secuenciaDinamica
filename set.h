//
// Created by jonathan on 12/9/25.
//

#ifndef UNTITLED_SET_H
#define UNTITLED_SET_H
#include "secuencia_dinamica.h"

typedef struct {
    void* clave;
    void* valor;
} NODO_SET;

// Estructura principal del SET
typedef struct {
    int tamanio_clave;
    int tamanio_valor;
    SECUENCIA_DINAMICA* datos;
    int (*funcion_ordenar)(const void*, const void*);
} SET;


SET* nuevo_set(int tamanio_clave, int tamanio_valor, int(*funcion_ordenar)(const void *, const void *));

int tamanio_set (SET*);

void* buscar_set(SET*, void*);

void insertar_set(SET*, void*, void*);

void eliminar_set(SET*, void*);

void* buscar_max_set(SET*);

void* buscar_min_set(SET*);

void* buscar_siguiente_set(SET*, void*);

void* buscar_anterior_set(SET*, void*);

#endif //UNTITLED_SET_H