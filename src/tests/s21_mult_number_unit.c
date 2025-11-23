#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: умножение матрицы на число
START_TEST(test_mult_number_unit_ok) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int res = s21_mult_number(&A, 2, &result);
  ck_assert_int_eq(res, OK);

  // Проверим, что результат умножения правильный
  ck_assert_double_eq(result.matrix[0][0], 2);
  ck_assert_double_eq(result.matrix[0][1], 4);
  ck_assert_double_eq(result.matrix[1][0], 6);
  ck_assert_double_eq(result.matrix[1][1], 8);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение матрицы на ноль (результат - нулевая матрица)
START_TEST(test_mult_number_unit_zero) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int res = s21_mult_number(&A, 0, &result);
  ck_assert_int_eq(res, OK);

  // Проверим, что результат - нулевая матрица
  ck_assert_double_eq(result.matrix[0][0], 0);
  ck_assert_double_eq(result.matrix[0][1], 0);
  ck_assert_double_eq(result.matrix[1][0], 0);
  ck_assert_double_eq(result.matrix[1][1], 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение матрицы на отрицательное число
START_TEST(test_mult_number_unit_negative) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int res = s21_mult_number(&A, -2, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], -2);
  ck_assert_double_eq(result.matrix[0][1], -4);
  ck_assert_double_eq(result.matrix[1][0], -6);
  ck_assert_double_eq(result.matrix[1][1], -8);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: умножение матрицы на единицу (результат - сама матрица)
START_TEST(test_mult_number_unit_identity) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int res = s21_mult_number(&A, 1, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq(result.matrix[0][0], 1);
  ck_assert_double_eq(result.matrix[0][1], 2);
  ck_assert_double_eq(result.matrix[1][0], 3);
  ck_assert_double_eq(result.matrix[1][1], 4);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: NULL указатель на матрицу
START_TEST(test_mult_number_unit_null_matrix) {
  matrix_t result;
  s21_create_matrix(2, 2, &result);

  int res = s21_mult_number(NULL, 2, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&result);
}
END_TEST

// Тест: NULL указатель на результат
START_TEST(test_mult_number_unit_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_mult_number(&A, 2, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST
START_TEST(test_mult_number_rectangular) {
  matrix_t A = {0}, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 3, &A), OK);

  for (int i = 0, v = 1; i < 2; ++i)
    for (int j = 0; j < 3; ++j) A.matrix[i][j] = v++;

  int res = s21_mult_number(&A, 10.0, &R);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 3);

  double expect[2][3] = {{10, 20, 30}, {40, 50, 60}};
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 3; ++j)
      ck_assert_double_eq(R.matrix[i][j], expect[i][j]);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_fraction) {
  matrix_t A = {0}, R = {0};
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.5;
  A.matrix[0][1] = 2.5;
  A.matrix[1][0] = -4.0;
  A.matrix[1][1] = 0.2;

  int res = s21_mult_number(&A, 0.5, &R);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.75, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], 1.25, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], -2.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.1, 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_reuse) {
  matrix_t A = {0}, R = {0};
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_mult_number(&A, 3, &R), OK);
  ck_assert_double_eq(R.matrix[1][1], 12.0);

  ck_assert_int_eq(s21_mult_number(&A, -1, &R), OK);

  ck_assert_double_eq(R.matrix[0][0], -1.0);
  ck_assert_double_eq(R.matrix[0][1], -2.0);
  ck_assert_double_eq(R.matrix[1][0], -3.0);
  ck_assert_double_eq(R.matrix[1][1], -4.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

Suite *s21_mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_mult_number_unit_ok);
  tcase_add_test(tc, test_mult_number_unit_zero);
  tcase_add_test(tc, test_mult_number_unit_negative);
  tcase_add_test(tc, test_mult_number_unit_identity);
  tcase_add_test(tc, test_mult_number_unit_null_matrix);
  tcase_add_test(tc, test_mult_number_unit_null_result);
  tcase_add_test(tc, test_mult_number_rectangular);
  tcase_add_test(tc, test_mult_number_fraction);
  tcase_add_test(tc, test_mult_number_reuse);

  suite_add_tcase(s, tc);
  return s;
}