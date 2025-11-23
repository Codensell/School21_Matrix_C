#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: определитель 2x2
START_TEST(test_determinant_2x2_ok) {
  matrix_t A;
  double det = 0;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 6;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 8;

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, 14.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: определитель 3x3
START_TEST(test_determinant_3x3_ok) {
  matrix_t A;
  double det = 0;
  s21_create_matrix(3, 3, &A);

  double vals[3][3] = {{6, 1, 1}, {4, -2, 5}, {2, 8, 7}};

  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) A.matrix[i][j] = vals[i][j];

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, -306.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: определитель 1x1
START_TEST(test_determinant_1x1) {
  matrix_t A;
  double det = 0;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, 42.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: неквадратная матрица
START_TEST(test_determinant_not_square) {
  matrix_t A;
  double det = 0;
  s21_create_matrix(2, 3, &A);

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: NULL указатель на матрицу
START_TEST(test_determinant_null_matrix) {
  double det = 0;
  int res = s21_determinant(NULL, &det);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

// Тест: NULL указатель на переменную для результата
START_TEST(test_determinant_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_determinant(&A, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_determinant_suite(void) {
  Suite *s = suite_create("s21_determinant");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_determinant_2x2_ok);
  tcase_add_test(tc, test_determinant_3x3_ok);
  tcase_add_test(tc, test_determinant_1x1);
  tcase_add_test(tc, test_determinant_not_square);
  tcase_add_test(tc, test_determinant_null_matrix);
  tcase_add_test(tc, test_determinant_null_result);

  suite_add_tcase(s, tc);
  return s;
}