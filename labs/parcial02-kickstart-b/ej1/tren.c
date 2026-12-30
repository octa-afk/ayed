#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "tren.h"

struct _tren {
    struct _locomotora * locomotora;
};

struct _locomotora {
    struct _vagon * vagon;
    int combustible;
    bool fundida;
};

struct _vagon {
    int aceite;
    bool trabado;
};

/**
 * @brief Crea un tren nuevo en perfectas condiciones
 *
 */
tren_t tren_nuevo() {
    tren_t tren;

    tren = malloc(sizeof(struct _tren));

    tren->locomotora = malloc(sizeof(struct _locomotora));
    tren->locomotora->combustible = COMBUSTIBLE_MAXIMO;
    tren->locomotora->fundida = false;

    tren->locomotora->vagon = malloc(sizeof(struct _vagon));
    tren->locomotora->vagon->aceite = ACEITE_OPTIMO;
    tren->locomotora->vagon->trabado = false;

    return tren;
}

/**
 * @brief Usa el tren, provocando cambios en su estado
 *
 */
void viajar(tren_t tren,
            int combustible, bool fundida,
            int aceite_vagon, bool trabado_vagon) {
    tren->locomotora->combustible = combustible;
    tren->locomotora->fundida = fundida;
    tren->locomotora->vagon->aceite = aceite_vagon;
    tren->locomotora->vagon->trabado = trabado_vagon;
}

/** 
 * @brief Verifica si el tren está en perfectas condiciones
 *
 */
bool verificar_tren(tren_t tren) {
    bool b1 = tren->locomotora->combustible == COMBUSTIBLE_MAXIMO;
    bool b2 = tren->locomotora->fundida == false;
    bool b3 = tren->locomotora->vagon->aceite == ACEITE_OPTIMO;
    bool b4 = tren->locomotora->vagon->trabado == false;
    return (b1 && b2 && b3 && b4);
}

/**
 * @brief Imprime en pantalla un tren
 *
 */
void mostrar_tren(tren_t tren) {
    printf(" locomotora              vagon\n");
    printf(" combustible            aceite\n");
    printf("     %i                 %i\n", tren->locomotora->combustible, tren->locomotora->vagon->aceite);
    printf("  fundida?             trabado?\n");
    printf("     %i                   %i\n", tren->locomotora->fundida, tren->locomotora->vagon->trabado);
}

/**
 * @brief Repara el tren, dejándolo en PERFECTAS CONDICIONES
 *
 * Si la locomotora está fundida la REEMPLAZA por una nueva (liberar memoria y
 * alojar memoria nueva). Si no está fundida, NO LA REEMPLAZA.
 * Además, queda con COMBUSTIBLE MÁXIMO.
 *
 * Si el vagón está trabado lo REEMPLAZA por uno nuevo (liberar memoria y
 * alojar memoria nueva). Si no está trabado, NO LO REEMPLAZA.
 * Además, queda con ACEITE ÓPTIMO.
 */
void reparar_tren(tren_t tren) {

    //
    // COMPLETAR!!
    //

}

/**
 * @brief Destruye el tren, liberando toda la memoria
 *
 */
void destruir_tren(tren_t tren) {
    free(tren->locomotora->vagon);
    free(tren->locomotora);
    free(tren);
}
