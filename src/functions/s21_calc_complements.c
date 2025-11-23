#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (!A || !result || A->matrix == NULL) {
    return ERR_INCORRECT;
  }
  if (A->rows != A->columns) {
    return ERR_CALC;
  }

  int size = A->rows;

  if (size == 1) {
    return ERR_CALC;
  }

  if (s21_create_matrix(size, size, result) != 0) {
    return ERR_INCORRECT;
  }

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      matrix_t minor;
      if (s21_create_matrix(size - 1, size - 1, &minor) != 0) {
        s21_remove_matrix(result);
        return ERR_INCORRECT;
      }

      for (int row = 0, minor_row = 0; row < size; row++) {
        if (row == i) continue;
        for (int col = 0, minor_col = 0; col < size; col++) {
          if (col == j) continue;
          minor.matrix[minor_row][minor_col++] = A->matrix[row][col];
        }
        minor_row++;
      }

      double minor_det = 0.0;
      int det_status = s21_determinant(&minor, &minor_det);
      s21_remove_matrix(&minor);
      if (det_status != 0) {
        s21_remove_matrix(result);
        return det_status;
      }
      double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
      result->matrix[i][j] = sign * minor_det;
    }
  }
  return SUCCESS;
}