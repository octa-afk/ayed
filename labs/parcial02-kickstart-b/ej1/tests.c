#include <stdio.h>
#include "tren.h"

#define N_TESTCASES 9

int main() {
    // representación de un solo caso de test
    struct testcase {
        int combustible;
        bool fundida;
        int aceite_vagon;
        bool trabado_vagon;
    };

    // casos de test (uno por línea)
    struct testcase tests[N_TESTCASES] = {
        { COMBUSTIBLE_MAXIMO, true, ACEITE_OPTIMO, false }, // locomotora fundida
        { COMBUSTIBLE_MAXIMO, false, ACEITE_OPTIMO, true }, // vagon trabado
        { COMBUSTIBLE_MAXIMO, true, ACEITE_OPTIMO, true },  // todo roto
        { 0, false, ACEITE_OPTIMO, false },                 // locomotora sin combustible
        { COMBUSTIBLE_MAXIMO, false, 11, false },           // vagon sin aceite
        { 0, false, 11, false },                            // varios problemas
        { 0, true, 11, false },                             // varios problemas
        { 0, false, 11, true },                             // varios problemas
        { 0, true, 11, true },                              // varios problemas
    };

    printf("TESTING reparar_tren\n");

    for (int i=0; i < N_TESTCASES; i++) {
        printf("Test case %i: ", i+1);

        // creamos un tren nuevo
        tren_t tren = tren_nuevo();

        // lo usamos
        viajar(tren, tests[i].combustible, tests[i].fundida,
                     tests[i].aceite_vagon, tests[i].trabado_vagon);

        // TEST! llamamos la función a testear
        reparar_tren(tren);

        // chequeamos si se arregló el tren
        if (verificar_tren(tren)) {
            printf("OK\n");
        } else {
            printf("FAILED\n");
        }

        destruir_tren(tren);
    }

    return 0;
}
