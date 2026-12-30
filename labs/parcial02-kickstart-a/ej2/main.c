#include "battle.h"
#include "list.h"
#include <stdio.h>

list read_input(int n) {
    list l = empty();
    int value;

    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        l = addr(l, value);
    }

    return l;
}

/**
 * @brief Pide la cantidad de jugadas, lee las listas de ambos jugadores,
 *        las compara y muestra el ganador final.
 */
int main() {
    int n;
    // pedir cantidad de rondas
    printf("Cantidad de rondas: ");
    scanf("%d", &n);

    // leer lista del jugador 1
    printf("Jugador 1 — ingrese %d enteros:\n", n);
    list l1 = read_input(n);

    // leer lista del jugador 2
    printf("Jugador 2 — ingrese %d enteros:\n", n);
    list l2 = read_input(n);

    // mostrar las listas ingresadas
    printf("Jugador 1: ");
    print_list(l1);
    printf("Jugador 2: ");
    print_list(l2);

    // comparar las listas ronda por ronda
    list results = battle(l1, l2);
    printf("Resultados de ronda (0=empate, 1=P1, 2=P2): ");
    print_list(results);

    // contar victorias de cada jugador
    int p1 = 0, p2 = 0;
    for (int i = 0; i < length(results); i++) {
        int r = index(results, i);
        if (r == 1) p1++;
        else if (r == 2) p2++;
    }
    // mostrar resultado final
    printf("Final — P1: %d, P2: %d\n", p1, p2);
    if (p1 > p2)
        printf("Gana el jugador 1\n");
    else if (p2 > p1)
        printf("Gana el jugador 2\n");
    else
        printf("Empate\n");

    // liberar memoria
    destroy_list(results);
    destroy_list(l1);
    destroy_list(l2);
    return 0;
}
