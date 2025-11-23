#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: корректная 3x3 матрица
START_TEST(test_complements_3x3_ok) {
  matrix_t A, result, expected;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &expected);

  double vals[3][3] = {{1, 2, 3}, {0, 4, 2}, {5, 2, 1}};

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = vals[i][j];

  double comps[3][3] = {{0, 10, -20}, {4, -14, 8}, {-8, -2, 4}};

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) expected.matrix[i][j] = comps[i][j];

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq_tol(result.matrix[i][j], expected.matrix[i][j], 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&expected);
}
END_TEST

// Тест: неквадратная матрица 2x3
START_TEST(test_complements_not_square) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: слишком маленькая матрица 1x1
START_TEST(test_complements_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: NULL указатель на матрицу
START_TEST(test_complements_null_matrix) {
  matrix_t result;
  int res = s21_calc_complements(NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

// Тест: NULL указатель на результат
START_TEST(test_complements_null_result) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_calc_complements(&A, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

// Тест: граничный случай 2x2
START_TEST(test_complements_2x2) {
  matrix_t A, result, expected;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 1;

  expected.matrix[0][0] = 1;
  expected.matrix[0][1] = -2;
  expected.matrix[1][0] = -4;
  expected.matrix[1][1] = 3;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);

  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 2; j++)
      ck_assert_double_eq_tol(result.matrix[i][j], expected.matrix[i][j], 1e-7);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&expected);
}
END_TEST

Suite *s21_calc_complements_suite(void) {
  Suite *s = suite_create("s21_calc_complements");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_complements_3x3_ok);
  tcase_add_test(tc, test_complements_2x2);
  tcase_add_test(tc, test_complements_1x1);
  tcase_add_test(tc, test_complements_not_square);
  tcase_add_test(tc, test_complements_null_matrix);
  tcase_add_test(tc, test_complements_null_result);

  suite_add_tcase(s, tc);
  return s;
}