#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: обычное вычитание двух матриц
START_TEST(test_sub_matrix_ok) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 3.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 1.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 4.0;
  A.matrix[2][0] = 9.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 7.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 1.0;
  B.matrix[0][2] = 1.0;
  B.matrix[1][0] = 1.0;
  B.matrix[1][1] = 1.0;
  B.matrix[1][2] = 1.0;
  B.matrix[2][0] = 1.0;
  B.matrix[2][1] = 1.0;
  B.matrix[2][2] = 1.0;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 2.0);
  ck_assert_double_eq(result.matrix[0][1], 1.0);
  ck_assert_double_eq(result.matrix[0][2], 0.0);
  ck_assert_double_eq(result.matrix[1][0], 5.0);
  ck_assert_double_eq(result.matrix[1][1], 4.0);
  ck_assert_double_eq(result.matrix[1][2], 3.0);
  ck_assert_double_eq(result.matrix[2][0], 8.0);
  ck_assert_double_eq(result.matrix[2][1], 7.0);
  ck_assert_double_eq(result.matrix[2][2], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: несовпадение размеров матриц
START_TEST(test_sub_matrix_invalid_size) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(2, 3, &B);

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: вычитание матрицы с нулевыми элементами
START_TEST(test_sub_matrix_zero_elements) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 0.0;
  A.matrix[0][1] = 0.0;
  A.matrix[0][2] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 0.0;
  A.matrix[1][2] = 0.0;
  A.matrix[2][0] = 0.0;
  A.matrix[2][1] = 0.0;
  A.matrix[2][2] = 0.0;

  B.matrix[0][0] = 0.0;
  B.matrix[0][1] = 0.0;
  B.matrix[0][2] = 0.0;
  B.matrix[1][0] = 0.0;
  B.matrix[1][1] = 0.0;
  B.matrix[1][2] = 0.0;
  B.matrix[2][0] = 0.0;
  B.matrix[2][1] = 0.0;
  B.matrix[2][2] = 0.0;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 0.0);
  ck_assert_double_eq(result.matrix[0][1], 0.0);
  ck_assert_double_eq(result.matrix[0][2], 0.0);
  ck_assert_double_eq(result.matrix[1][0], 0.0);
  ck_assert_double_eq(result.matrix[1][1], 0.0);
  ck_assert_double_eq(result.matrix[1][2], 0.0);
  ck_assert_double_eq(result.matrix[2][0], 0.0);
  ck_assert_double_eq(result.matrix[2][1], 0.0);
  ck_assert_double_eq(result.matrix[2][2], 0.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: вычитание матрицы с отрицательными значениями
START_TEST(test_sub_matrix_negative_values) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0;
  A.matrix[2][1] = -8.0;
  A.matrix[2][2] = -9.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0;
  B.matrix[1][1] = 5.0;
  B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0;
  B.matrix[2][1] = 8.0;
  B.matrix[2][2] = 9.0;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], -2.0);
  ck_assert_double_eq(result.matrix[0][1], -4.0);
  ck_assert_double_eq(result.matrix[0][2], -6.0);
  ck_assert_double_eq(result.matrix[1][0], -8.0);
  ck_assert_double_eq(result.matrix[1][1], -10.0);
  ck_assert_double_eq(result.matrix[1][2], -12.0);
  ck_assert_double_eq(result.matrix[2][0], -14.0);
  ck_assert_double_eq(result.matrix[2][1], -16.0);
  ck_assert_double_eq(result.matrix[2][2], -18.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// 1) NULL вместо A
START_TEST(test_sub_matrix_null_A) {
  matrix_t B, R;
  s21_create_matrix(2, 2, &B);
  int res = s21_sub_matrix(NULL, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

// 2) NULL вместо B
START_TEST(test_sub_matrix_null_B) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  int res = s21_sub_matrix(&A, NULL, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

// 3) NULL вместо result
START_TEST(test_sub_matrix_null_result) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  int res = s21_sub_matrix(&A, &B, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// 4) Граничный случай 1×1
START_TEST(test_sub_matrix_1x1) {
  matrix_t A, B, R;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);
  A.matrix[0][0] = 42.5;
  B.matrix[0][0] = 2.5;
  int res = s21_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq(R.matrix[0][0], 40.0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// 5) Большие и дробные значения (нет переполнения, просто проверка точности)
START_TEST(test_sub_matrix_fractional) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.234;
  B.matrix[0][0] = 0.234;
  A.matrix[0][1] = -5.678;
  B.matrix[0][1] = -0.678;
  A.matrix[1][0] = 9.0;
  B.matrix[1][0] = 1.0;
  A.matrix[1][1] = 0.0;
  B.matrix[1][1] = -3.14;
  int res = s21_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[0][1], -5.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][0], 8.0, 1e-7);
  ck_assert_double_eq_tol(R.matrix[1][1], 3.14, 1e-7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// Тест: A.rows == 0 → ERR_INCORRECT
START_TEST(test_sub_matrix_A_zero_rows) {
  matrix_t A, B, R = {0};

  ck_assert_int_eq(s21_create_matrix(2, 2, &A), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), OK);

  A.rows = 0;
  int res = s21_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: B.columns < 0 → ERR_INCORRECT
START_TEST(test_sub_matrix_B_negative_columns) {
  matrix_t A, B, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), OK);

  B.columns = -5;
  int res = s21_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_sub_matrix_suite(void) {
  Suite *s = suite_create("s21_sub_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_sub_matrix_ok);
  tcase_add_test(tc, test_sub_matrix_invalid_size);
  tcase_add_test(tc, test_sub_matrix_zero_elements);
  tcase_add_test(tc, test_sub_matrix_negative_values);
  tcase_add_test(tc, test_sub_matrix_null_A);
  tcase_add_test(tc, test_sub_matrix_null_B);
  tcase_add_test(tc, test_sub_matrix_null_result);
  tcase_add_test(tc, test_sub_matrix_1x1);
  tcase_add_test(tc, test_sub_matrix_fractional);
  tcase_add_test(tc, test_sub_matrix_A_zero_rows);
  tcase_add_test(tc, test_sub_matrix_B_negative_columns);

  suite_add_tcase(s, tc);
  return s;
}