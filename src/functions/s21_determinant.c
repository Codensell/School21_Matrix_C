#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_determinant(matrix_t *A, double *result) {
  if (!A || !result || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    return ERR_INCORRECT;
  }
  if (A->rows != A->columns) {
    return ERR_CALC;
  }

  int size = A->rows;
  if (size == 1) {
    *result = A->matrix[0][0];
    return SUCCESS;
  }
  if (size == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return SUCCESS;
  }

  double det = 0.0;
  for (int col = 0; col < size; ++col) {
    matrix_t minor;
    if (s21_create_matrix(size - 1, size - 1, &minor) != 0) {
      return ERR_INCORRECT;
    }

    for (int j = 1; j < size; j++) {
      int minor_col = 0;
      for (int k = 0; k < size; k++) {
        if (k == col) continue;
        minor.matrix[j - 1][minor_col] = A->matrix[j][k];
        minor_col++;
      }
    }

    double minor_det;
    int det_status = s21_determinant(&minor, &minor_det);
    s21_remove_matrix(&minor);

    if (det_status != SUCCESS) {
      return det_status;
    }

    double sign = (col % 2 == 0) ? 1.0 : -1.0;
    det += sign * A->matrix[0][col] * minor_det;

    s21_remove_matrix(&minor);
  }
  *result = det;
  return SUCCESS;
}