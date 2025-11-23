#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: умножение двух матриц
START_TEST(test_mult_matrix_ok) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 8;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], 19);
  ck_assert_double_eq(result.matrix[0][1], 22);
  ck_assert_double_eq(result.matrix[1][0], 43);
  ck_assert_double_eq(result.matrix[1][1], 50);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение матрицы на единичную матрицу (результат - сама матрица)
START_TEST(test_mult_matrix_identity) {
  matrix_t A, identity, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &identity);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  identity.matrix[0][0] = 1;
  identity.matrix[0][1] = 0;
  identity.matrix[1][0] = 0;
  identity.matrix[1][1] = 1;

  int res = s21_mult_matrix(&A, &identity, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], 1);
  ck_assert_double_eq(result.matrix[0][1], 2);
  ck_assert_double_eq(result.matrix[1][0], 3);
  ck_assert_double_eq(result.matrix[1][1], 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&identity);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение матрицы на нулевую матрицу (результат - нулевая матрица)
START_TEST(test_mult_matrix_zero) {
  matrix_t A, zero, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &zero);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  zero.matrix[0][0] = 0;
  zero.matrix[0][1] = 0;
  zero.matrix[1][0] = 0;
  zero.matrix[1][1] = 0;

  int res = s21_mult_matrix(&A, &zero, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], 0);
  ck_assert_double_eq(result.matrix[0][1], 0);
  ck_assert_double_eq(result.matrix[1][0], 0);
  ck_assert_double_eq(result.matrix[1][1], 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&zero);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение несовместимых матриц (например, 2x3 на 3x2)
START_TEST(test_mult_matrix_incompatible) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  s21_create_matrix(2, 2, &result);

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

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], 58);
  ck_assert_double_eq(result.matrix[0][1], 64);
  ck_assert_double_eq(result.matrix[1][0], 139);
  ck_assert_double_eq(result.matrix[1][1], 154);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: NULL указатель на первую матрицу
START_TEST(test_mult_matrix_null_matrix_A) {
  matrix_t B, result;
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &result);

  int res = s21_mult_matrix(NULL, &B, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: NULL указатель на вторую матрицу
START_TEST(test_mult_matrix_null_matrix_B) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  int res = s21_mult_matrix(&A, NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: NULL указатель на результат
START_TEST(test_mult_matrix_null_result) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  int res = s21_mult_matrix(&A, &B, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_1x1) {
  matrix_t A = {0}, B = {0}, R = {0};
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.5;
  s21_create_matrix(1, 1, &B);
  B.matrix[0][0] = 2.0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 85.0, 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_row_by_col) {
  matrix_t A = {0}, B = {0}, R = {0};
  s21_create_matrix(1, 3, &A);
  s21_create_matrix(3, 1, &B);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  B.matrix[0][0] = 4;
  B.matrix[1][0] = 5;
  B.matrix[2][0] = 6;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);

  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 32.0, 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_col_by_row) {
  matrix_t A = {0}, B = {0}, R = {0};
  s21_create_matrix(3, 1, &A);
  s21_create_matrix(1, 2, &B);
  A.matrix[0][0] = 2;
  A.matrix[1][0] = 3;
  A.matrix[2][0] = 4;
  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);

  double want[3][2] = {{10, 12}, {15, 18}, {20, 24}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 2; j++)
      ck_assert_double_eq_tol(R.matrix[i][j], want[i][j], 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_floats_and_negatives) {
  matrix_t A = {0}, B = {0}, R = {0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = -1.5;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.25;
  A.matrix[1][1] = -4.75;
  B.matrix[0][0] = 0.5;
  B.matrix[0][1] = -1.0;
  B.matrix[1][0] = -2.0;
  B.matrix[1][1] = 3.0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);

  ck_assert_double_eq_tol(R.matrix[0][0], -4.75, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], 7.5, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], 11.125, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], -17.5, 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_reuse_result) {
  matrix_t A = {0}, B = {0}, R = {0};

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 1;
  B.matrix[0][0] = 2;
  B.matrix[0][1] = 3;
  B.matrix[1][0] = 4;
  B.matrix[1][1] = 5;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);

  A.matrix[0][0] = 10;
  A.matrix[0][1] = 20;
  A.matrix[1][0] = 30;
  A.matrix[1][1] = 40;
  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 10 * 1 + 20 * 3, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], 10 * 2 + 20 * 4, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], 30 * 1 + 40 * 3, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], 30 * 2 + 40 * 4, 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_zero_dimension) {
  matrix_t A = {0}, B = {0}, R = {0};

  A.rows = 0;
  A.columns = 5;
  A.matrix = NULL;
  B.rows = 5;
  B.columns = 0;
  B.matrix = NULL;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), INCORRECT_MATRIX);
}
END_TEST

Suite *s21_mult_matrix_suite(void) {
  Suite *s = suite_create("s21_mult_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_mult_matrix_ok);
  tcase_add_test(tc, test_mult_matrix_identity);
  tcase_add_test(tc, test_mult_matrix_zero);
  tcase_add_test(tc, test_mult_matrix_incompatible);
  tcase_add_test(tc, test_mult_matrix_null_matrix_A);
  tcase_add_test(tc, test_mult_matrix_null_matrix_B);
  tcase_add_test(tc, test_mult_matrix_null_result);
  tcase_add_test(tc, test_mult_matrix_1x1);
  tcase_add_test(tc, test_mult_matrix_row_by_col);
  tcase_add_test(tc, test_mult_matrix_col_by_row);
  tcase_add_test(tc, test_mult_matrix_floats_and_negatives);
  tcase_add_test(tc, test_mult_matrix_reuse_result);
  tcase_add_test(tc, test_mult_matrix_zero_dimension);

  suite_add_tcase(s, tc);
  return s;
}