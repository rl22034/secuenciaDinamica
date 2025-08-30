//
// Created by jonathan on 28/8/25.
//
#include "secuencia_dinamica.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

SECUENCIA_DINAMICA *nueva_secuencia_dinamica(int tamanio_dato) {
    // Validar parámetros
    if (tamanio_dato <= 0) {
        return NULL;
    }

    // Reservar memoria para la estructura principal
    SECUENCIA_DINAMICA *salida = malloc(sizeof(SECUENCIA_DINAMICA));

    if (salida != NULL) {
        // Inicializar todos los campos
        salida->capacidad = 10; // Límite máximo de elementos
        salida->tamanio_dato = tamanio_dato; // Tamaño de cada dato
        salida->tamanio = 0; // Empieza vacía (sin elementos)
        salida->HEAD = NULL; // No hay primer elemento
        salida->TAIL = NULL; // No hay último elemento
    }
    return salida;
}

int tamanio_secuencia_dinamica(SECUENCIA_DINAMICA *seq) {
    if (seq != NULL) {
        return seq->tamanio;
    }
    return -1;
}

void liberar_secuencia_dinamica(SECUENCIA_DINAMICA *seq) {
    if (seq != NULL) {
        TUPLA_DINAMICA *actual = seq->HEAD;
        while (actual != NULL) {
            TUPLA_DINAMICA *siguiente = actual->next;
            free(actual->dato);
            free(actual);
            actual = siguiente;
        }
        free(seq);
    }
}

void push_secuencia_dinamica(SECUENCIA_DINAMICA *seq, void *dato) {
    if (seq != NULL && dato != NULL) {
        //reservo el espacio de memoria par la caja que contendra el dato
        TUPLA_DINAMICA *nuevo_nodo = malloc(sizeof(TUPLA_DINAMICA));
        if (nuevo_nodo != NULL) {
            //reservo el espacio de memoria del dato a dentro de la caja
            nuevo_nodo->dato = malloc(seq->tamanio_dato);
            if (nuevo_nodo->dato != NULL) {
                memcpy(nuevo_nodo->dato, dato, seq->tamanio_dato); //recibe (destino, origen, tamaño)
                nuevo_nodo->next = NULL;

                //por si la lista estaba vacia al momento de hacer push
                if (seq->HEAD == NULL) {
                    seq->HEAD = nuevo_nodo;
                    seq->TAIL = nuevo_nodo;

                    //esto es por si ya habia un nodo
                } else {
                    seq->TAIL->next = nuevo_nodo; //el next del nodo anterior apunta al nuvo nodo
                    seq->TAIL = nuevo_nodo; //la cola apunta al ultimo nodo
                }
                seq->tamanio++;
            } else {
                free(nuevo_nodo);
            }
        }
    }
}

void *get_at_secuencia_dinamica(SECUENCIA_DINAMICA *seq, int posicion) {
    if (seq != NULL && posicion >= 0 && posicion <= seq->tamanio && seq->HEAD != NULL) {
        TUPLA_DINAMICA *nuevo_nodo = seq->HEAD;
        for (int i = 0; i < posicion; i++) {
            nuevo_nodo = nuevo_nodo->next;
            if (nuevo_nodo == NULL) {
                return NULL;
            }
        }
        return nuevo_nodo->dato;
    }
}

void *get_last_secuencia_dinamica(SECUENCIA_DINAMICA *seq) {
    if (seq == NULL || seq->TAIL == NULL || seq->tamanio == 0) {
        return NULL;
    }

    return seq->TAIL->dato;
}

void insert_at_secuencia_dinamica(SECUENCIA_DINAMICA *seq, void *dato, int posicion) {
    if (seq != NULL && dato != NULL && posicion >= 0 && posicion <= seq->tamanio) {
        TUPLA_DINAMICA *nuevo_nodo = malloc(sizeof(TUPLA_DINAMICA));
        if (nuevo_nodo != NULL) {
            //reservo el espacio de memoria del dato a dentro de la caja
            nuevo_nodo->dato = malloc(seq->tamanio_dato);
            if (nuevo_nodo->dato != NULL) {
                memcpy(nuevo_nodo->dato, dato, seq->tamanio_dato);

                //insertar al inicio
                if (posicion == 0) {
                    nuevo_nodo->next = seq->HEAD;
                    seq->HEAD = nuevo_nodo;
                    if (seq->TAIL == NULL) {
                        // si la lista esta acia
                        seq->TAIL = nuevo_nodo;
                    }

                    // en caso de insertar al ultimo
                } else if (posicion == seq->tamanio) {
                    nuevo_nodo->next = NULL;

                    // Si la lista no estaba vacía, conectar el último nodo
                    if (seq->TAIL != NULL) {
                        seq->TAIL->next = nuevo_nodo;
                    }

                    // Actualizar TAIL al nuevo nodo
                    seq->TAIL = nuevo_nodo;

                    //insertar entre nodos
                } else {
                    TUPLA_DINAMICA *nodo_anterior = seq->HEAD;
                    for (int i = 0; i < posicion - 1; i++) {
                        nodo_anterior = nodo_anterior->next;
                    }
                    // Realizar el enlace para insertar el nuevo nodo
                    nuevo_nodo->next = nodo_anterior->next;
                    nodo_anterior->next = nuevo_nodo;
                }
                seq->tamanio++;
            } else {
                free(nuevo_nodo);
            }
        }
    }
}


