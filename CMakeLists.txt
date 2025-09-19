cmake_minimum_required(VERSION 3.25)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable( main.c
        secuencia_dinamica.c
        secuencia_dinamica.h
       # test/secuencia_dinamica_test.c
        set.c
        set.h)

add_executable(prueba_secuencia_dinamica test/secuencia_dinamica_test.c secuencia_dinamica.c secuencia_dinamica.h)
target_link_libraries(prueba_secuencia_dinamica criterion)
add_test(NAME secuencia_dinamica COMMAND prueba_secuencia_dinamica)

# 1. Crear un ejecutable para las pruebas del set
add_executable(prueba_set test/set_test.c
        set.c
        set.h
        secuencia_dinamica.c
        secuencia_dinamica.h
        test/set_test.c)

# 2. Enlaza el ejecutable con la librería Criterion
target_link_libraries(prueba_set criterion)

# 3. Agrega la prueba para que CTest la pueda ejecutar
add_test(NAME set COMMAND prueba_set)
