#include "list.h"
#include "game.h"

#include <stdbool.h>
#include <stdio.h>

#define MAX_LENGTH 10
#define N_TESTCASES_GAME 8

#define ROCK    0
#define PAPER   1
#define SCISSORS 2

// construye una lista a partir de un arreglo
// (usa los constructores de lista empty y addl)
list array_to_list(int array[], int length) {
    list result;
    result = empty();

    // agregamos al revés ya que usamos addl
    for (int i = length; i > 0; i--) {
        result = addl(array[i-1], result);
    }

    return result;
}

// chequea si dos listas son iguales
// (usa las funciones de listas length e index)
bool is_equal_to(list l1, list l2) {
    int len1 = length(l1);
    int len2 = length(l2);
    int i = 0;
    while (i < len1 && i < len2 && index(l1, i) == index(l2, i)) {
        i++;
    }
    return i == len1 && len1 == len2;
}

// Testeo de la función game()
void test_game() {
    struct game_testcase {
        int l1[MAX_LENGTH];
        int l1_length;
        int l2[MAX_LENGTH];
        int l2_length;
        int result[MAX_LENGTH];
        int result_length;
    };

    struct game_testcase tests[N_TESTCASES_GAME] = {
        { {},                       0, {},                       0, {},     0 },
        { {SCISSORS},               1, {},                       0, {},     0 },
        { {},                       0, {SCISSORS},               1, {},     0 },
        { {ROCK},                   1, {ROCK},                   1, {0},    1 },
        { {PAPER},                  1, {ROCK},                   1, {1},    1 },
        { {SCISSORS},               1, {ROCK},                   1, {2},    1 },
        { {PAPER,SCISSORS,SCISSORS},3, {ROCK,SCISSORS,ROCK},     3, {1,0,2},3 },
        { {PAPER,SCISSORS,SCISSORS},3, {ROCK,SCISSORS},          2, {1,0},  2 },
    };

    list l1, l2, l1_copy, l2_copy, result, expected_result;

    printf("TESTING game\n");

    for (int i = 0; i < N_TESTCASES_GAME; i++) {
        printf("Test case %i: ", i + 1);

        l1 = array_to_list(tests[i].l1, tests[i].l1_length);
        l2 = array_to_list(tests[i].l2, tests[i].l2_length);
        expected_result = array_to_list(tests[i].result, tests[i].result_length);

        result = game(l1, l2);

        bool result_ok = is_equal_to(result, expected_result);
        destroy_list(expected_result);
        destroy_list(result);

        l1_copy = array_to_list(tests[i].l1, tests[i].l1_length);
        l2_copy = array_to_list(tests[i].l2, tests[i].l2_length);
        bool input1_ok = is_equal_to(l1, l1_copy);
        bool input2_ok = is_equal_to(l2, l2_copy);
        destroy_list(l1_copy);
        destroy_list(l2_copy);
        destroy_list(l1);
        destroy_list(l2);

        if (result_ok && input1_ok && input2_ok) {
            printf("OK\n");
        } else if (!result_ok) {
            printf("FAILED: incorrect result\n");
        } else {
            printf("FAILED: input modified\n");
        }
    }
}

int main() {
    test_game();

    return 0;
}
