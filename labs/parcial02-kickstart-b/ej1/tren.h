#ifndef _TREN_H
#define _TREN_H

#include <stdbool.h>

#define COMBUSTIBLE_MAXIMO 10000
#define ACEITE_OPTIMO 100

typedef struct _tren * tren_t;


/**
 * @brief Crea un tren nuevo en perfectas condiciones
 *
 */
tren_t tren_nuevo();

/**
 * @brief Usa el tren, provocando cambios en su estado
 *
 */
void viajar(tren_t tren,
            int combustible, bool fundida,
            int aceite_vagon, bool trabado_vagon);

/** 
 * @brief Verifica si el tren está en perfectas condiciones
 *
 */
bool verificar_tren(tren_t tren);

/** 
 * @brief Imprime en pantalla un tren
 *
 */
void mostrar_tren(tren_t tren);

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
void reparar_tren(tren_t tren);

/**
 * @brief Destruye el tren, liberando toda la memoria
 *
 */
void destruir_tren(tren_t tren);

#endif
