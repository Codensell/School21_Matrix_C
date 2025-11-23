#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL) {
    return ERR_INCORRECT;
  }

  result->matrix = NULL;
  result->rows = 0;
  result->columns = 0;

  double det = 0.0;
  int det_status = s21_determinant(A, &det);
  if (det_status != 0 || det == 0.0) {
    return ERR_CALC;
  }

  if (A->rows == 1) {
    if (s21_create_matrix(1, 1, result)) {
      return ERR_INCORRECT;
    }
    result->matrix[0][0] = 1.0 / A->matrix[0][0];
    return SUCCESS;
  }

  matrix_t complements = {0};
  if (s21_calc_complements(A, &complements) != 0) {
    return ERR_INCORRECT;
  }

  matrix_t transpose = {0};
  if (s21_transpose(&complements, &transpose) != 0) {
    s21_remove_matrix(&complements);
    return ERR_INCORRECT;
  }

  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    s21_remove_matrix(&complements);
    s21_remove_matrix(&transpose);
    return ERR_INCORRECT;
  }

  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = transpose.matrix[i][j] / det;
    }
  }

  s21_remove_matrix(&complements);
  s21_remove_matrix(&transpose);

  return SUCCESS;
}