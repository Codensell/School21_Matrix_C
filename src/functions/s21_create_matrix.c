#include <stdlib.h>

#include "../s21_matrix.h"

#define SUCCESS 0
#define ERR_INCORRECT 1
#define ERR_CALC 2

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) {
    return ERR_INCORRECT;
  }
  result->matrix = NULL;
  result->rows = 0;
  result->columns = 0;

  if ((size_t)rows > SIZE_MAX / sizeof(double *)) {
    return ERR_INCORRECT;
  }

  double **matrix = malloc(rows * sizeof(double *));
  if (matrix == NULL) {
    return ERR_INCORRECT;
  }

  for (int i = 0; i < rows; i++) {
    if ((size_t)columns > SIZE_MAX / sizeof(double)) {
      for (int j = 0; j < i; j++) {
        free(matrix);
        return ERR_INCORRECT;
      }
    }
    matrix[i] = calloc(columns, sizeof(double));
    if (matrix[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(matrix[j]);
      }
      free(matrix);
      return ERR_INCORRECT;
    }
  }

  result->matrix = matrix;
  result->rows = rows;
  result->columns = columns;

  return SUCCESS;
}
