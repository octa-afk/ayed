#include "battle.h"
#include "list.h"

/**
 * @brief Compara dos listas elemento por elemento.
 *        El ganador de cada ronda es el elemento de mayor valor.
 * @param l1 Lista de jugadas del jugador 1.
 * @param l2 Lista de jugadas del jugador 2.
 * @return Una nueva lista donde cada elemento es 0 (empate), 1 (gana P1) o 2 (gana P2).
 *         Solo compara hasta el largo de la lista más corta.
 */
list battle(list l1, list l2){
    list resultados = empty();
    for(int i = 0; i < length(l1) && i < length(l2); i++){
        if(index(l1, i) > index(l2,i)){
            resultados = addr(resultados, 1);
        }
        else if(index(l1, i) < index(l2,i)){
            resultados = addr(resultados, 2);
        }
        else{
            resultados = addr(resultados, 0);
        }
    }

    return resultados;
}
