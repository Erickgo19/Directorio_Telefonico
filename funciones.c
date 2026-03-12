#include <stdlib.h>
#include "funciones.h"
#include <stdio.h>
#include <string.h>

#include "fecha_hora.h"


//FUNCION PARA ENCONTRAR EL ULTIMO ID GUARDADO

static int generar_id() {
    FILE *a_l = fopen("DIRECTORIO.DIR", "rb");
    if (a_l == NULL) return 0;

    fseek(a_l, 0, SEEK_END);
    int id = ftell(a_l) / sizeof(Clientes);
    fclose(a_l);
    return id;
}


//FUNCION AGREGAR CLIENTES

void Agregar_clientes(size_t n, FILE *log) {
    FILE *a_c = fopen("DIRECTORIO.DIR", "ab");
    if (a_c == NULL) {
        perror("\nError al abrir el archivo");
        return;
    }

    for (size_t i = 0; i < n; i++) {
        Clientes cliente;
        cliente.id = generar_id() + (int)i;
        printf("\nID asignado: %d", cliente.id);
        printf("\nIngrese los nombres del cliente: ");
        scanf(" %[^\n]s", cliente.nombres);
        printf("\nIngrese los apellidos del cliente: ");
        scanf(" %[^\n]s", cliente.apellidos);
        printf("\nIngrese el numero telefonico del cliente: ");
        scanf(" %[^\n]s", cliente.num_telefono);
        printf("\nIngrese la direccion del cliente: ");
        scanf(" %[^\n]s", cliente.direccion);
        fwrite(&cliente, sizeof(Clientes), 1, a_c);


        //AGREGAR LOG

        char *fecha = obtener_fecha();
        fprintf(log, "Creacion  | %s | %s\n", cliente.num_telefono, fecha);

    }

    fclose(a_c);
}


//FUNCION ELIMINAR

void eliminar_cliente(FILE *log) {
    FILE *a_l = fopen("DIRECTORIO.DIR", "rb");
    FILE *a_t = fopen("temporal.bin", "wb");

    if (a_l == NULL) {
        printf("\nEl archivo no existe o esta vacio.");
        if (a_t != NULL) fclose(a_t);
        return;
    }

    int id_a_borrar;
    int encontrado = 0;
    Clientes c_aux;

    printf("\nIngrese el ID del cliente que quiera eliminar: ");
    scanf("%d", &id_a_borrar);

    while (fread(&c_aux, sizeof(Clientes), 1, a_l) == 1) {
        if (c_aux.id == id_a_borrar) {
            encontrado = 1;
            printf("\nCliente con ID %d encontrado y saltado.\n", c_aux.id);


            //AGREGAR LOG

            char *fecha = obtener_fecha();
            fprintf(log, "Eliminacion  | %s | %s\n", c_aux.num_telefono, fecha);



        } else {
            fwrite(&c_aux, sizeof(Clientes), 1, a_t);
        }
    }

    fclose(a_l);
    fclose(a_t);

    if (encontrado == 1) {
        remove("DIRECTORIO.DIR");
        rename("temporal.bin", "DIRECTORIO.DIR");
        printf("\nProceso terminado: Cliente eliminado con exito.\n");
    } else {
        remove("temporal.bin");
        printf("\nNo se encontro ningun cliente con el ID: %d\n", id_a_borrar);
    }
}



// FUNCION MODIFICAR

void modificarCliente(FILE *log) {
    FILE *archivo;
    Clientes c;
    int idBuscar;
    int encontrado = 0;


    archivo = fopen("DIRECTORIO.DIR", "rb+");


    if(archivo == NULL)
    {
        printf("No existe el archivo\n");
        return;
    }


    printf("Ingrese el ID del cliente a modificar: ");
    scanf("%d", &idBuscar);


    while(fread(&c, sizeof(Clientes), 1, archivo) == 1)
    {
        if(c.id == idBuscar)
        {
            printf("Nuevo nombre: ");
            scanf(" %[^\n]", c.nombres);


            printf("Nuevo apellido: ");
            scanf(" %[^\n]", c.apellidos);


            printf("Nuevo telefono: ");
            scanf(" %[^\n]", c.num_telefono);


            printf("Nueva direccion: ");
            scanf(" %[^\n]", c.direccion);


            fseek(archivo, -sizeof(Clientes), SEEK_CUR);


            fwrite(&c, sizeof(Clientes), 1, archivo);


            printf("Cliente modificado correctamente\n");
            encontrado = 1;



            //AGREGAR LOG

            char *fecha = obtener_fecha();
            fprintf(log, "Modificacion  | %s | %s\n", c.num_telefono, fecha);



            break;

        }
    }


    if(!encontrado)
    {
        printf("Cliente no encontrado\n");
    }


    fclose(archivo);
}





//FUNCION BUSCAR


void buscarCliente()
{
    FILE *archivo;
    Clientes c;
    char buscar[50];
    int encontrado = 0;


    archivo = fopen("DIRECTORIO.DIR", "rb");


    if(archivo == NULL)
    {
        printf("No existe el archivo\n");
        return;
    }


    printf("Ingrese nombre o apellido a buscar: ");
    scanf(" %[^\n]", buscar);


    while(fread(&c, sizeof(Clientes), 1, archivo) == 1)
    {
        if(strcmp(c.nombres, buscar) == 0 || strcmp(c.apellidos, buscar) == 0)
        {
            printf("\nCliente encontrado:\n");
            printf("ID: %d\n", c.id);
            printf("Nombres: %s\n", c.nombres);
            printf("Apellidos: %s\n", c.apellidos);
            printf("Telefono: %s\n", c.num_telefono);
            printf("Direccion: %s\n", c.direccion);
            printf("-------------------------\n");


            encontrado = 1;
        }
    }


    if(!encontrado)
    {
        printf("Cliente no encontrado\n");
    }


    fclose(archivo);
}





//FUNCION LISTAR CLIENTES

void Listar_clientes() {
    FILE *a_l = fopen("DIRECTORIO.DIR", "rb");
    if (a_l == NULL) {
        printf("\nEl archivo no existe o esta vacio.\n");
        return;
    }

    Clientes c_aux;
    printf("\n--- LISTA DE CLIENTES ---");
    while (fread(&c_aux, sizeof(Clientes), 1, a_l) == 1) {
        printf("\nID: %d | Nombres: %s | Apellidos: %s | Telefono: %s | Direccion: %s",
               c_aux.id, c_aux.nombres, c_aux.apellidos, c_aux.num_telefono, c_aux.direccion);
    }
    fclose(a_l);
}