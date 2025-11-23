#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!A || !B || !result) {
    return ERR_INCORRECT;
  }
  if (!A->matrix || !B->matrix) {
    return ERR_INCORRECT;
  }
  if (A->rows <= 0 || A->columns <= 0 || B->rows <= 0 || B->columns <= 0) {
    return ERR_INCORRECT;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return ERR_CALC;
  }

  result->matrix = NULL;
  result->rows = 0;
  result->columns = 0;

  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    result->matrix = NULL;
    result->rows = result->columns = 0;
    return ERR_INCORRECT;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }
  return SUCCESS;
}