#include <stdio.h>
#include "tren.h"

int main() {
    // EJEMPLO DE USO DEL TREN

    // declaro variable para el tren
    tren_t tren;

    // creo un tren nuevo
    tren = tren_nuevo();

    // muestro el tren
    mostrar_tren(tren);

    // uso el tren y se funde la locomotora
    viajar(tren, COMBUSTIBLE_MAXIMO, true, ACEITE_OPTIMO, false);

    // verifico el tren
    if (verificar_tren(tren)) {
        printf("El tren está Ok\n");
    } else {
        printf("El tren se rompió!\n");
    }

    // reparo el tren
    reparar_tren(tren);

    // verifico el tren de nuevo
    if (verificar_tren(tren)) {
        printf("El tren se arreglo!\n");
    } else {
        printf("El tren sigue roto\n");
    }

    // destruyo el tren
    destruir_tren(tren);
}
