//
// Created by jonathan on 28/8/25.
//
#include "../secuencia_dinamica.h"
#include <criterion/criterion.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

Test(SecuenciaDinamicaTest, testNuevaSecuenciaDinamica) {
    SECUENCIA_DINAMICA* seq = nueva_secuencia_dinamica(sizeof(int));
    //cr_assert_eq(seq->capacidad, 10);

    cr_assert_eq(seq->tamanio_dato, sizeof(int));
    cr_assert_eq(seq->tamanio, 0);
    cr_assert_eq(seq->HEAD, NULL);
    cr_assert_eq(seq->TAIL, NULL);
    cr_assert(seq!=NULL);
    free(seq);
}

Test(SecuenciaEstaticaTest, testTamanioSecuenciaDinamica) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int esperado=0;
    int resultado = tamanio_secuencia_dinamica(seq);

    cr_assert_eq(resultado, esperado);


}

Test(SecuenciaDinamicaTest, testPushSecuenciaDinamica) {
    SECUENCIA_DINAMICA* seq = nueva_secuencia_dinamica(sizeof(int));
    int esperado = 1;
    int dato = 2;
    push_secuencia_dinamica(seq, &dato);
    int resultado = tamanio_secuencia_dinamica(seq);
    cr_assert_eq(esperado, resultado);
    liberar_secuencia_dinamica(seq);
}
Test(SecuenciaDinamicaTest, testGetAtSecuenciaDinamica) {
    SECUENCIA_DINAMICA* seq = nueva_secuencia_dinamica(sizeof(int));
    int dato1 = 2;
    int dato2 = 3;
    int dato3 = 4;

    push_secuencia_dinamica(seq, &dato1);
    push_secuencia_dinamica(seq, &dato2);
    push_secuencia_dinamica(seq, &dato3);

    int tamanio = tamanio_secuencia_dinamica(seq);
    int valor1 = *((int *)get_at_secuencia_dinamica(seq,0));
    int valor2 = *((int *)get_at_secuencia_dinamica(seq,1));
    int valor3 = *((int *)get_at_secuencia_dinamica(seq,2));

    cr_assert_eq(tamanio, 3);
    cr_assert_eq(valor1, dato1);
    cr_assert_eq(valor2, dato2);
    cr_assert_eq(valor3, dato3);
    liberar_secuencia_dinamica(seq);
}

Test(SecuenciaDinamicaTest, testGetLastSecuenciaDinamica) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int dato1 = 2;
    int dato2 = 3;
    int dato3 = 4;

    push_secuencia_dinamica(seq, &dato1);
    push_secuencia_dinamica(seq, &dato2);
    push_secuencia_dinamica(seq, &dato3);

    int valor3 = *((int *)get_at_secuencia_dinamica(seq,2));
    cr_assert_eq(valor3, dato3);
    liberar_secuencia_dinamica(seq);
}

Test(SecuenciaDinamicaTest, testInsertAtSecuenciaDinamica) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));

    // Datos de prueba
    int dato1 = 10;
    int dato2 = 20;
    int dato3 = 30;
    int dato4 = 15; // Para insertar en el medio

    // 1. Insertar en lista vacía (posición 0)
    insert_at_secuencia_dinamica(seq, &dato1, 0);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 1);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 0)), 10);

    // 2. Insertar al final
    insert_at_secuencia_dinamica(seq, &dato2, 1);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 2);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 1)), 20);

    // 3. Insertar al inicio (debe quedar: 30, 10, 20)
    insert_at_secuencia_dinamica(seq, &dato3, 0);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 3);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 0)), 30);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 1)), 10);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 2)), 20);

    // 4. Insertar en el medio (debe quedar: 30, 15, 10, 20)
    insert_at_secuencia_dinamica(seq, &dato4, 1);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 4);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 0)), 30);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 1)), 15);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 2)), 10);
    cr_assert_eq(*((int *) get_at_secuencia_dinamica(seq, 3)), 20);

    // 5. Test de validaciones (no deben cambiar el tamaño)
    int tamanio_antes = tamanio_secuencia_dinamica(seq);
    insert_at_secuencia_dinamica(NULL, &dato1, 0);        // seq NULL
    insert_at_secuencia_dinamica(seq, NULL, 0);           // dato NULL
    insert_at_secuencia_dinamica(seq, &dato1, -1);        // posición negativa
    insert_at_secuencia_dinamica(seq, &dato1, 10);        // posición fuera de rango
    cr_assert_eq(tamanio_secuencia_dinamica(seq), tamanio_antes);

    liberar_secuencia_dinamica(seq);
}

Test(SecuenciaDinamicaTest, testdeleteFirstSUnElementoecuencia) {

    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int dato = 42;

    push_secuencia_dinamica(seq, &dato);
    delete_first_secuencia_dinamica(seq);

    cr_assert_eq(tamanio_secuencia_dinamica(seq), 0);
    cr_assert_null(seq->HEAD);
    cr_assert_null(seq->TAIL);
    cr_assert_null(get_at_secuencia_dinamica(seq, 0));

    liberar_secuencia_dinamica(seq);
}
Test(SecuenciaDinamicaTest, testdeleteFirstuencia) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int dato1 = 2;
    int dato2 = 3;
    int dato3 = 4;

    push_secuencia_dinamica(seq, &dato1);
    push_secuencia_dinamica(seq, &dato2);
    push_secuencia_dinamica(seq, &dato3);

    delete_first_secuencia_dinamica(seq);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 2);
    int valor1 = *((int *)get_at_secuencia_dinamica(seq,0));
    int valor2 = *((int *)get_at_secuencia_dinamica(seq,1));

    cr_assert_eq(valor1, dato2);
    cr_assert_eq(valor2, dato3);
    liberar_secuencia_dinamica(seq);

}
Test(SecuenciaDinamicaTest, testDeleteLastMultiplesElementos) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int dato1 = 2;
    int dato2 = 3;
    int dato3 = 4;

    push_secuencia_dinamica(seq, &dato1);
    push_secuencia_dinamica(seq, &dato2);
    push_secuencia_dinamica(seq, &dato3);

    delete_last_secuencia_dinamica(seq);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 2);
    int valor1 = *((int *)get_at_secuencia_dinamica(seq,0));
    int valor2 = *((int *)get_at_secuencia_dinamica(seq,1));

    cr_assert_eq(valor1, dato1);
    cr_assert_eq(valor2, dato2);
    liberar_secuencia_dinamica(seq);
}

Test(SecuenciaDinamicaTest, testDeleteLastUnElemento) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int dato1 = 42;

    push_secuencia_dinamica(seq, &dato1);
    delete_last_secuencia_dinamica(seq);

    cr_assert_eq(tamanio_secuencia_dinamica(seq), 0);
    cr_assert_null(seq->HEAD);
    cr_assert_null(seq->TAIL);
    cr_assert_null(get_at_secuencia_dinamica(seq, 0));

    liberar_secuencia_dinamica(seq);
}

Test(SecuenciaDinamicaTest, testDeleteAtIntermedio) {
    SECUENCIA_DINAMICA *seq = nueva_secuencia_dinamica(sizeof(int));
    int datos[] = {10, 20, 30, 40};

    for(int i = 0; i < 4; i++) {
        push_secuencia_dinamica(seq, &datos[i]);
    }

    delete_at_secuencia_dinamica(seq, 1);
    cr_assert_eq(tamanio_secuencia_dinamica(seq), 3);
    cr_assert_eq(*((int *)get_at_secuencia_dinamica(seq, 0)), 10);
    cr_assert_eq(*((int *)get_at_secuencia_dinamica(seq, 1)), 30);
    cr_assert_eq(*((int *)get_at_secuencia_dinamica(seq, 2)), 40);

    liberar_secuencia_dinamica(seq);
}