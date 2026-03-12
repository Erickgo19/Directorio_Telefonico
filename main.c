#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "fecha_hora.h"
#include "funciones.h"

int main(void) {

    char *nombre = nombrar_log();
    if (nombre == NULL) { return 1; }
    FILE *log = fopen(nombre, "a");
    if (log == NULL) { return 1; }

    int opcion;
    do {

        printf("\n----------MENU----------");
        printf("\n1. Agregar cliente");
        printf("\n2. Eliminar cliente");
        printf("\n3. Modificar cliente");
        printf("\n4. Buscar cliente");
        printf("\n5. Listar clientes");
        printf("\n6. Salir\n");
        printf("\nOpcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                int n;
                printf("\nCuantos clientes desea agregar? ");
                scanf("%zu", &n);
                Agregar_clientes(n, log);
                break;

            case 2:
                eliminar_cliente(log);
                break;

            case 3:
                modificarCliente(log);
                break;

            case 4:
                buscarCliente();
                break;

            case 5:
                Listar_clientes();
                break;

            default:
                printf("\nOpcion invalida\n");

        }

    } while (opcion != 6);

    fclose(log);

    return 0;
}
