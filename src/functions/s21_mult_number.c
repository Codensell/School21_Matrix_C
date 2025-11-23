#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (!A || !result || !A->matrix) {
    return ERR_INCORRECT;
  }
  if (A->rows < 1 || A->columns < 1) {
    return ERR_INCORRECT;
  }
  if (result->matrix) {
    s21_remove_matrix(result);
  }
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    return ERR_INCORRECT;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return SUCCESS;
}
