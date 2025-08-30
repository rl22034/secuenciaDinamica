cmake_minimum_required(VERSION 3.25)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled main.c
        secuencia_dinamica.c
        secuencia_dinamica.h
        test/secuencia_dinamica_test.c)

add_executable(prueba_secuencia_dinamica test/secuencia_dinamica_test.c secuencia_dinamica.c secuencia_dinamica.h)
target_link_libraries(prueba_secuencia_dinamica criterion)
add_test(NAME secuencia_dinamica COMMAND prueba_secuencia_dinamica)
