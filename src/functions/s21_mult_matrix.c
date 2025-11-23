#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!A || !B || !result) {
    return ERR_INCORRECT;
  }
  if (A->rows < 1 || A->columns < 1 || B->rows < 1 || B->columns < 1) {
    return ERR_INCORRECT;
  }
  if (A->columns != B->rows) {
    return ERR_CALC;
  }

  if (s21_create_matrix(A->rows, B->columns, result) != 0) {
    return ERR_INCORRECT;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      result->matrix[i][j] = 0.0;
      for (int n = 0; n < A->columns; n++) {
        result->matrix[i][j] += A->matrix[i][n] * B->matrix[n][j];
      }
    }
  }
  return SUCCESS;
}
