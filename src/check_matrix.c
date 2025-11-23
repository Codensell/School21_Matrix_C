#include <stdio.h>

#include "s21_matrix.h"

int main(void) {
  matrix_t A, B, R;
  double det;
  int status;

  // 1) Создание матриц
  status = s21_create_matrix(2, 3, &A);
  if (status) {
    printf("create A failed\n");
    return 1;
  }
  status = s21_create_matrix(3, 2, &B);
  if (status) {
    printf("create B failed\n");
    return 1;
  }

  // Заполним A и B примерными значениями
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  B.matrix[0][0] = 7;
  B.matrix[0][1] = 8;
  B.matrix[1][0] = 9;
  B.matrix[1][1] = 10;
  B.matrix[2][0] = 11;
  B.matrix[2][1] = 12;

  // 2) Умножение матриц
  status = s21_mult_matrix(&A, &B, &R);
  if (status != 0) {
    printf("mult_matrix failed: %d\n", status);
  } else {
    printf("A * B =\n");
    for (int i = 0; i < R.rows; i++) {
      for (int j = 0; j < R.columns; j++) printf("%8.2f", R.matrix[i][j]);
      printf("\n");
    }
  }
  s21_remove_matrix(&R);

  // 3) Транспонирование
  status = s21_transpose(&A, &R);
  if (status == 0) {
    printf("Transpose(A) =\n");
    for (int i = 0; i < R.rows; i++) {
      for (int j = 0; j < R.columns; j++) printf("%8.2f", R.matrix[i][j]);
      printf("\n");
    }
    s21_remove_matrix(&R);
  }

  // 4) Сумма и разность A+A, A-A
  status = s21_sum_matrix(&A, &A, &R);
  printf("A + A = status %d\n", status);
  s21_remove_matrix(&R);

  status = s21_sub_matrix(&A, &A, &R);
  printf("A - A = status %d\n", status);
  s21_remove_matrix(&R);

  // 5) Умножение на число
  status = s21_mult_number(&A, 2.5, &R);
  printf("A * 2.5 = status %d\n", status);
  s21_remove_matrix(&R);

  // 6) Детеминант матрицы 2x2 (неопределён)  творим квадратную
  s21_remove_matrix(&A);
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;
  status = s21_determinant(&A, &det);
  printf("det(A)= %g (status %d)\n", det, status);

  // 7) Алгебраические дополнения и обратная матрица
  matrix_t C;
  status = s21_calc_complements(&A, &C);
  printf("calc_complements status %d\n", status);
  matrix_t T;
  status = s21_transpose(&C, &T);
  printf("transpose complements status %d\n", status);
  matrix_t Inv;
  status = s21_inverse_matrix(&A, &Inv);
  printf("inverse_matrix status %d\n", status);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&T);
  s21_remove_matrix(&Inv);

  return 0;
}
