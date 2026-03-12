cmake_minimum_required(VERSION 4.1)
project(Directorio_Telefonico C)

set(CMAKE_C_STANDARD 11)

add_executable(Directorio_Telefonico main.c
        fecha_hora.c
        fecha_hora.h
        funciones.c
        funciones.h
)
