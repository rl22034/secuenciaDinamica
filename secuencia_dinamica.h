//
// Created by jonathan on 28/8/25.
//

#ifndef UNTITLED_SECUENCIA_DINAMICA_H
#define UNTITLED_SECUENCIA_DINAMICA_H

typedef struct tupla_dinamica_struct {
    void *dato;
    struct tupla_dinamica_struct *next;
} TUPLA_DINAMICA;

typedef  struct secuencia_dinamica_struct {
    //int capacidad; //la capacidad lo que tiene disponible el espacio de memoria
    int tamanio_dato;//cuanto mide cada dato ingresado
    int tamanio;//el espcacio de memoria que tiene ocupado
    TUPLA_DINAMICA *HEAD;
    TUPLA_DINAMICA *TAIL;
}SECUENCIA_DINAMICA;



SECUENCIA_DINAMICA* nueva_secuencia_dinamica(int);

int tamanio_secuencia_dinamica(SECUENCIA_DINAMICA*);

void liberar_secuencia_dinamica(SECUENCIA_DINAMICA*);

void push_secuencia_dinamica(SECUENCIA_DINAMICA*, void*);

void insert_at_secuencia_dinamica(SECUENCIA_DINAMICA*, void*, int);

void *get_at_secuencia_dinamica(SECUENCIA_DINAMICA*, int);

void *get_last_secuencia_dinamica(SECUENCIA_DINAMICA*);

void delete_first_secuencia_dinamica(SECUENCIA_DINAMICA*);

void delete_last_secuencia_dinamica(SECUENCIA_DINAMICA*);

void delete_at_secuencia_dinamica(SECUENCIA_DINAMICA*, int);

#endif //UNTITLED_SECUENCIA_DINAMICA_H