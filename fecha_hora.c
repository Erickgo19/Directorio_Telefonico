//
// Created by erick on 11/3/2026.
//

#include <time.h>
#include "fecha_hora.h"

char* nombrar_log() {

    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);

    static char nombre[30];
    strftime(nombre, sizeof(nombre), "%d-%m-%y_%H.%M.%S.log", t);
    return nombre;
}

char* obtener_fecha() {

    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);

    static char fecha[30];
    strftime(fecha, sizeof(fecha), "%d-%m-%y_%H:%M:%S", t);
    return fecha;

}