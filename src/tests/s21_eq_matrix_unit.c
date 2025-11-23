#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: равные матрицы
START_TEST(test_eq_matrix_equal) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[0][2] = 3;
  B.matrix[1][0] = 4;
  B.matrix[1][1] = 5;
  B.matrix[1][2] = 6;
  B.matrix[2][0] = 7;
  B.matrix[2][1] = 8;
  B.matrix[2][2] = 9;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: матрицы с разными размерами
START_TEST(test_eq_matrix_different_size) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: матрицы с одинаковым размером, но различными элементами
START_TEST(test_eq_matrix_different_elements) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[0][2] = 4;
  B.matrix[1][0] = 4;
  B.matrix[1][1] = 5;
  B.matrix[1][2] = 6;
  B.matrix[2][0] = 7;
  B.matrix[2][1] = 8;
  B.matrix[2][2] = 9;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: NULL указатель на первую матрицу
START_TEST(test_eq_matrix_null_matrix_A) {
  matrix_t B;
  s21_create_matrix(3, 3, &B);

  int res = s21_eq_matrix(NULL, &B);
  ck_assert_int_eq(res, 0);

  s21_remove_matrix(&B);
}
END_TEST

// Тест: NULL указатель на вторую матрицу
START_TEST(test_eq_matrix_null_matrix_B) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  int res = s21_eq_matrix(&A, NULL);
  ck_assert_int_eq(res, 0);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_eq_matrix_suite(void) {
  Suite *s = suite_create("s21_eq_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_eq_matrix_equal);
  tcase_add_test(tc, test_eq_matrix_different_size);
  tcase_add_test(tc, test_eq_matrix_different_elements);
  tcase_add_test(tc, test_eq_matrix_null_matrix_A);
  tcase_add_test(tc, test_eq_matrix_null_matrix_B);

  suite_add_tcase(s, tc);
  return s;
}