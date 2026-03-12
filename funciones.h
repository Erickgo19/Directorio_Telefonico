//
// Created by erick on 11/3/2026.
//

#ifndef DIRECTORIO_TELEFONICO_FUNCIONES_H
#define DIRECTORIO_TELEFONICO_FUNCIONES_H
#include <stdio.h>

typedef struct {
    int id;
    char nombres[50];
    char apellidos[50];
    char num_telefono[20];
    char direccion[50];
}Clientes;

void Agregar_clientes(size_t n, FILE *log);
void eliminar_cliente(FILE *log);
void modificarCliente(FILE *log);
void buscarCliente();
void Listar_clientes();

#endif //DIRECTORIO_TELEFONICO_FUNCIONES_H