#include "../set.h"
#include <criterion/criterion.h>

#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Compara dos valores enteros.
 * @param a Puntero constante al primer entero.
 * @param b Puntero constante al segundo entero.
 * @return int Un valor negativo si a < b, 0 si a == b, y un valor positivo si a > b.
 */
int comparar_enteros(const void* a, const void* b) {
    const int* int_a = (const int*)a;
    const int* int_b = (const int*)b;

    if (*int_a < *int_b) {
        return -1;
    } else if (*int_a > *int_b) {
        return 1;
    } else {
        return 0;
    }
}


/**
 * @brief Compara dos cadenas de texto.
 * @param a Puntero constante a la primera cadena.
 * @param b Puntero constante a la segunda cadena.
 * @return int El resultado de strcmp, que sigue la convención requerida.
 */
int comparar_cadenas(const void* a, const void* b) {
    const char* str_a = (const char*)a;
    const char* str_b = (const char*)b;

    return strcmp(str_a, str_b);
}

Test(setTest, testNuevoSet) {
    // Caso de prueba 1: Creación exitosa de un set con parámetros válidos
    int tam_clave = sizeof(int);
    int tam_valor = sizeof(int);
    SET* mi_set = nuevo_set(tam_clave, tam_valor, comparar_enteros);

    cr_assert_not_null(mi_set, "La función nuevo_set debería devolver un puntero no nulo para entradas válidas.");
    cr_assert_eq(mi_set->tamanio_clave, tam_clave, "El tamaño de la clave no se inicializó correctamente.");
    cr_assert_eq(mi_set->tamanio_valor, tam_valor, "El tamaño del valor no se inicializó correctamente.");
    cr_assert_not_null(mi_set->datos, "El puntero a la secuencia dinámica debería ser válido.");
    cr_assert_eq(mi_set->datos->tamanio, 0, "El tamaño inicial de la secuencia dinámica debería ser 0.");
    cr_assert_not_null(mi_set->funcion_ordenar, "El puntero a la función de ordenar no debería ser nulo.");

    // Caso de prueba 2: Manejo de error para la función de comparación nula
    SET* set_con_funcion_nula = nuevo_set(tam_clave, tam_valor, NULL);
    cr_assert_not_null(set_con_funcion_nula, "La función debería manejar un puntero a función nulo y aun así devolver un set.");
    cr_assert_null(set_con_funcion_nula->funcion_ordenar, "El puntero a la función de ordenar debería ser nulo.");

    // Limpieza de memoria
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);

    liberar_secuencia_dinamica(set_con_funcion_nula->datos);
    free(set_con_funcion_nula);
}

Test(setTest, testTamanioSet) {
    SET* mi_set= nuevo_set(sizeof(int), sizeof(int), comparar_enteros);

    cr_assert_not_null(mi_set);

    // 2. Verificar que los campos del set se inicializaron correctamente
    cr_assert_eq(mi_set->tamanio_clave, sizeof(int));
    cr_assert_eq(mi_set->tamanio_valor, sizeof(int));

    // 3. Verificar que la secuencia dinámica interna se inicializó correctamente
    cr_assert_not_null(mi_set->datos, "La secuencia dinámica interna no debería ser nula.");
    cr_assert_eq(mi_set->datos->tamanio, 0, "El tamaño inicial de la secuencia dinámica debería ser 0.");
    cr_assert_eq(mi_set->datos->HEAD, NULL, "La cabeza de la secuencia dinámica debería ser NULL.");
    cr_assert_eq(mi_set->datos->TAIL, NULL, "La cola de la secuencia dinámica debería ser NULL.");

    // 4. Verificar que el puntero a la función de ordenamiento se asignó correctamente
    cr_assert_not_null(mi_set->funcion_ordenar, "La función de ordenamiento no debería ser nula.");

    // 5. Liberar la memoria para evitar memory leaks
    free(mi_set->datos);
    free(mi_set);
}

Test(setTest, testBuscarSet) {
    // 1. Crear el set y la secuencia dinámica interna
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    cr_assert_not_null(mi_set);

    // 2. Simular la inserción de elementos para tener algo que buscar
    int num1 = 10, num2 = 20;
    NODO_SET nodo1 = { .clave = &num1, .valor = &num1 };
    NODO_SET nodo2 = { .clave = &num2, .valor = &num2 };

    push_secuencia_dinamica(mi_set->datos, &nodo1);
    push_secuencia_dinamica(mi_set->datos, &nodo2);

    // 3. Probar la búsqueda de un elemento que existe
    void* encontrado = buscar_set(mi_set, &num1);
    cr_assert_not_null(encontrado, "Debería encontrar el número 10.");
    //printf("El número encontrado es: %d\n", *(int*)encontrado);

    // 4. Probar la búsqueda de un elemento que no existe
    int num_no_existente = 30;
    void* no_encontrado = buscar_set(mi_set, &num_no_existente);
    cr_assert_null(no_encontrado, "No debería encontrar el número 30.");


    // 5. Probar con un set nulo
    void* resultado_nulo = buscar_set(NULL, &num1);
    cr_assert_eq(resultado_nulo == NULL, 1, "La búsqueda en un set nulo debe devolver NULL.");

    // 6. Limpieza de memoria
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}
Test(setTest, testInsertSet) {
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    cr_assert_not_null(mi_set);

    int num1 = 10, num2 = 20;

    insertar_set(mi_set, &num1, &num1);
    cr_assert_eq(tamanio_set(mi_set),1); //verificar el tamaño
    cr_assert_not_null(buscar_set(mi_set, &num1)); //que no sea null

    insertar_set(mi_set, &num2, &num2);
    cr_assert_eq(tamanio_set(mi_set),2);
    cr_assert_not_null(buscar_set(mi_set, &num2));

    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}

Test(setTest, testEliminarSset){
    // 1. crear un set con 3 elementos
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    cr_assert_not_null(mi_set);
    int num1 = 10, num2 = 20, num3 = 30;
    insertar_set(mi_set, &num1, &num1);
    insertar_set(mi_set, &num2, &num2);
    insertar_set(mi_set, &num3, &num3);
    cr_assert_eq(tamanio_set(mi_set), 3, "El set debe tener 3 elementos antes de eliminar.");

    // 2. Probar la eliminación de un elemento que existe
    printf("Eliminando el número 20...\n");
    eliminar_set(mi_set, &num2);
    cr_assert_eq(tamanio_set(mi_set), 2, "El tamaño del set debe ser 2 después de eliminar un elemento.");
    cr_assert_null(buscar_set(mi_set, &num2), "El número 20 no debe estar en el set.");

    // 3. Probar la eliminación de un elemento que no existe
    printf("Intentando eliminar el número 40 (que no existe)...\n");
    int num_no_existente = 40;
    eliminar_set(mi_set, &num_no_existente);
    cr_assert_eq(tamanio_set(mi_set), 2, "El tamaño del set no debe cambiar.");

    // 4. Probar la eliminación de un set nulo
    printf("Intentando eliminar un elemento de un set nulo...\n");
    eliminar_set(NULL, &num1); // No debería causar un error

    // 5. Limpieza de memoria
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}
Test(setTest, testBuscarMaxSet) {
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    cr_assert_not_null(mi_set);
    int num1 = 10, num2 = 20, num3 = 30;
    insertar_set(mi_set, &num1, &num1);
    insertar_set(mi_set, &num2, &num2);
    insertar_set(mi_set, &num3, &num3);

    void* maximo = buscar_max_set(mi_set);
    cr_assert_not_null(maximo);
    cr_assert_eq(*(int*)maximo, 30);
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}


Test(setTest, testBuscarMinSet) {
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    cr_assert_not_null(mi_set);
    int num1 = 10, num2 = 40, num3 = 30;
    insertar_set(mi_set, &num1, &num1);
    insertar_set(mi_set, &num2, &num2);
    insertar_set(mi_set, &num3, &num3);

    void* maximo = buscar_max_set(mi_set);
    cr_assert_not_null(maximo);
    cr_assert_eq(*(int*)maximo, 40);
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}
Test(setTest, testBuscarSiguienteSet) {
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    for (int i=1; i<= 10; i++) {
        insertar_set(mi_set, &i, &i);
    }

    // Buscar siguientes múltiples veces
    for (int i = 1; i <= 5; i++) {
        int buscar = i * 2 - 1;  // Números impares
        void* resultado = buscar_siguiente_set(mi_set, &buscar);
        cr_assert_not_null(resultado, "Debería encontrar siguiente para %d", buscar);
        cr_assert_eq(*(int*)resultado, i * 2, "Siguiente de %d debería ser %d", buscar, i * 2);
    }
    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}

Test(setTest, testBuscarAnteriorSet) {
    SET* mi_set = nuevo_set(sizeof(int), sizeof(int), comparar_enteros);
    for (int i=1; i<= 10; i++) {
        insertar_set(mi_set, &i, &i);
    }
    // Buscar anteriores múltiples veces
    for (int i = 2; i <= 5; i++) {
        int buscar = i * 2 - 1;  // Números impares (3, 5, 7, 9)
        void* resultado = buscar_anterior_set(mi_set, &buscar);

        // El resultado esperado es el número par anterior
        int esperado = (i * 2) - 2;

        cr_assert_not_null(resultado, "Debería encontrar anterior para %d", buscar);
        cr_assert_eq(*(int*)resultado, esperado, "Anterior de %d debería ser %d", buscar, esperado);
    }
    // Caso borde: anterior de 1
    int clave_1 = 1;
    void* resultado_1 = buscar_anterior_set(mi_set, &clave_1);
    cr_assert_null(resultado_1, "No debería encontrar anterior para 1");

    liberar_secuencia_dinamica(mi_set->datos);
    free(mi_set);
}