//
// Created by jonathan on 12/9/25.
//

#include "set.h"
#include "secuencia_dinamica.h"
#include <stdlib.h>
#include <string.h>


SET* nuevo_set(int tamanio_clave, int tamanio_valor, int(*funcion_ordenar)(const void *, const void *)) {
    SET *nuevoset = (SET*) malloc(sizeof (SET));
    if (nuevoset != NULL) {
        nuevoset->tamanio_clave = tamanio_clave;
        nuevoset->tamanio_valor = tamanio_valor;
        // Asignación de memoria para la secuencia dinámica.
        nuevoset->datos = nueva_secuencia_dinamica(sizeof(NODO_SET));

        // Manejo de errores
        if(nuevoset->datos == NULL) {
            free(nuevoset);
            return NULL;
        }
        nuevoset->funcion_ordenar = funcion_ordenar;
        return nuevoset;
    }
    return NULL;
}

int tamanio_set (SET* set) {
    if (set != NULL) {
        return tamanio_secuencia_dinamica(set->datos);
    }
    return -1;
}

void* buscar_set(SET* set, void* clave) {
    if (set == NULL || clave == NULL)  {
        return NULL;
    }
    int tamanio_elementos = tamanio_secuencia_dinamica(set->datos);
    for (int i=0; i < tamanio_elementos; i++) {
        //obtener el nodo actual de la secuencia dinamica
        NODO_SET* nodo_actual = (NODO_SET*)get_at_secuencia_dinamica(set->datos,i);

        //llamar la funcion ordenar para saber si ya existe. retorna 0 si ya existe
        if (set->funcion_ordenar(clave, nodo_actual->clave)==0) {
            return nodo_actual->valor;
        }
    }
    return NULL;

}

void insertar_set(SET* set, void* clave, void* valor) {
    if (set == NULL || clave == NULL) {
        return;
    }

    // Usar buscar_set para verificar si el elemento ya existe.
    if (buscar_set(set, clave) != NULL) {
        return;
    }

    // 1. ASIGNACIÓN CRÍTICA: Se pide memoria para el nodo en el montón.
    NODO_SET* nuevo_nodo = (NODO_SET*)malloc(sizeof(NODO_SET));
    if (nuevo_nodo == NULL) {
        return;
    }

    // 2. ASIGNACIÓN CRÍTICA: Se pide memoria para la clave y el valor.
    // Esto hace que los datos sean independientes de las variables originales.
    nuevo_nodo->clave = malloc(set->tamanio_clave);
    if (nuevo_nodo->clave == NULL) {
        free(nuevo_nodo); // Limpiar si la asignación de clave falla.
        return;
    }

    nuevo_nodo->valor = malloc(set->tamanio_valor);
    if (nuevo_nodo->valor == NULL) {
        free(nuevo_nodo->clave); // Limpiar la clave si la asignación de valor falla.
        free(nuevo_nodo);
        return;
    }

    // 3. COPIA CRÍTICA: Se copian los datos de los parámetros a la nueva memoria.
    memcpy(nuevo_nodo->clave, clave, set->tamanio_clave);
    memcpy(nuevo_nodo->valor, valor, set->tamanio_valor);

    // Se inserta el nodo recién creado en la secuencia dinámica.
    push_secuencia_dinamica(set->datos, nuevo_nodo);
}

void eliminar_set(SET* set, void* clave) {
    if (set == NULL || clave == NULL) {
        return;
    }
    TUPLA_DINAMICA* actual = set->datos->HEAD;
    int posicion = 0;

    while (actual != NULL) {
        NODO_SET* nodo_actual = (NODO_SET*) actual->dato;
        if (set->funcion_ordenar(clave, nodo_actual->clave)==0) {
            delete_at_secuencia_dinamica(set->datos,posicion);
            return;
        }
        actual = actual->next;
        posicion++;
    }
}


void* buscar_max_set(SET* set) {
    if (set == NULL || tamanio_secuencia_dinamica(set->datos)==0){
        return NULL;
    }

    //para comenzar el primero es el mayor
    void* max = ((NODO_SET*)get_at_secuencia_dinamica(set->datos,0))->clave;

    //comparamos hasta encontrar el mayor
    int tamanio = tamanio_secuencia_dinamica(set->datos);
    for (int i=1; i < tamanio; i++) {
        void* candidato = ((NODO_SET*)get_at_secuencia_dinamica(set->datos,i))->clave;
        if (set->funcion_ordenar(candidato, max)>0) {
            max = candidato;
        }
    }
 return max;

}
void* buscar_min_set(SET* set) {
    if (set == NULL || tamanio_secuencia_dinamica(set->datos)==0){
        return NULL;
    }

    //para comenzar el primero es el menor
    void* mn = ((NODO_SET*)get_at_secuencia_dinamica(set->datos,0))->clave;

    //comparamos hasta encontrar el menor
    int tamanio = tamanio_secuencia_dinamica(set->datos);
    for (int i=1; i < tamanio; i++) {
        void* candidato = ((NODO_SET*)get_at_secuencia_dinamica(set->datos,i))->clave;
        if (set->funcion_ordenar(candidato, mn)<0) {
            mn = candidato;
        }
    }
    return mn;
}

void* buscar_siguiente_set(SET *set, void *clave) {
    if (set == NULL || clave == NULL || tamanio_secuencia_dinamica(set->datos)==0) {
        return NULL;
    }

    void* siguiente= NULL;
    int tamanio = tamanio_secuencia_dinamica(set->datos);

    for (int i=1; i < tamanio; i++) {
        void* candidato =((NODO_SET*)get_at_secuencia_dinamica(set->datos,i))->clave;

        // ¿Es el candidato MAYOR que la clave dada?
        if (set->funcion_ordenar(candidato, clave) > 0) {

            // Si es el primer candidato, O si es MENOR que nuestro actual "siguiente".
            if (siguiente == NULL || set->funcion_ordenar(candidato, siguiente) < 0) {
                siguiente = candidato;
            }
        }
    }
    return siguiente;
}

void* buscar_anterior_set(SET* set, void* clave) {
    if (set == NULL || clave == NULL || tamanio_secuencia_dinamica(set->datos) == 0) {
        return NULL;
    }

    void* anterior = NULL;
    int tamanio = tamanio_secuencia_dinamica(set->datos);

    for (int i = 0; i < tamanio; i++) {
        void* candidato = ((NODO_SET*)get_at_secuencia_dinamica(set->datos, i))->clave;

        // Comprobar si el candidato es MENOR que la clave dada.
        if (set->funcion_ordenar(candidato, clave) < 0) {

            // Si es el primer candidato, o es MAYOR que nuestro "anterior" actual.
            if (anterior == NULL || set->funcion_ordenar(candidato, anterior) > 0) {
                anterior = candidato;
            }
        }
    }
    return anterior;
}