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
        int pivot = k;
        double max_val = fabs(mat->data[k][k]);
        for (int i = k + 1; i < n; i++) {
            double val = fabs(mat->data[i][k]);
            if (val > max_val) {
                max_val = val;
                pivot = i;
            }
        }
        if (max_val < 1e-12) {
            return 1;
        }
        if (pivot != k) {
            double* tmp_row = mat->data[k];
            mat->data[k] = mat->data[pivot];
            mat->data[pivot] = tmp_row;

            double tmp_b = b->data[k][0];
            b->data[k][0] = b->data[pivot][0];
            b->data[pivot][0] = tmp_b;
        }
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
