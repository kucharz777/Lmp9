#include "backsubst.h"
#include <math.h>
#include "mat_io.h"
#include <stddef.h>
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
    if (mat == NULL || b == NULL || x == NULL || mat->r != mat->c || mat->r != b->r || b->c != 1 ||x->c != 1 || mat->r != x->r ) {
        return 2;
    }
    int n = mat->r;
    for( int k = 0; k < n; k++ ) {
        if( fabs(mat->data[k][k]) < 1e-12 )
            return 1;
    }
    for( int i = n-1; i > -1; i-- ) {
        double sum = b->data[i][0];
        for( int j = i + 1; j < n; j++ ) {
            sum -= mat->data[i][j] * x->data[j][0];
        }
        x->data[i][0] = sum / mat->data[i][i];
    }
	return 0;
}


