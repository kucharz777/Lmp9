#include "gauss.h"
#include <math.h>
#include <stddef.h>

/**
 * Zwraca 0 - eliminacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix* mat, Matrix* b) {
    if (mat == NULL || b == NULL || mat->r != mat->c || mat->r != b->r || b->c != 1) {
        return 1;
    }

    int n = mat->r;

    for (int k = 0; k < n - 1; k++) {
        double max = mat->data[k][k];
        int max_row = k;
        for (int p = k + 1; p < n; p++) {
            if( fabs(max) < fabs(mat->data[p][k]) ) { 
                max = mat->data[p][k];
                max_row = p;
            }
        }
        if ( fabs(max) < 1e-12 ) {
            return 1;
        }

        double *tmp = mat->data[k];
        mat->data[k] = mat->data[max_row];
        mat->data[max_row] = tmp;

        double *tmp_b = b->data[k];
        b->data[k] = b->data[max_row];
        b->data[max_row] = tmp_b;

                

        for (int i = k + 1; i < n; i++) {
            double factor = mat->data[i][k] / mat->data[k][k];
            mat->data[i][k] = 0.0;

            for (int j = k + 1; j < n; j++) {
                mat->data[i][j] -= factor * mat->data[k][j];
            }
            b->data[i][0] -= factor * b->data[k][0];
        }
    }

    if (fabs(mat->data[n - 1][n - 1]) < 1e-12) {
        return 1;
    }

    return 0;
}

