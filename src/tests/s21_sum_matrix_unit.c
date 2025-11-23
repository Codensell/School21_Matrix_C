#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: обычное сложение двух матриц
START_TEST(test_sum_matrix_ok) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 9.0;
  B.matrix[0][1] = 8.0;
  B.matrix[0][2] = 7.0;
  B.matrix[1][0] = 6.0;
  B.matrix[1][1] = 5.0;
  B.matrix[1][2] = 4.0;
  B.matrix[2][0] = 3.0;
  B.matrix[2][1] = 2.0;
  B.matrix[2][2] = 1.0;

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 10.0);
  ck_assert_double_eq(result.matrix[0][1], 10.0);
  ck_assert_double_eq(result.matrix[0][2], 10.0);
  ck_assert_double_eq(result.matrix[1][0], 10.0);
  ck_assert_double_eq(result.matrix[1][1], 10.0);
  ck_assert_double_eq(result.matrix[1][2], 10.0);
  ck_assert_double_eq(result.matrix[2][0], 10.0);
  ck_assert_double_eq(result.matrix[2][1], 10.0);
  ck_assert_double_eq(result.matrix[2][2], 10.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: несовпадение размеров матриц
START_TEST(test_sum_matrix_invalid_size) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(2, 3, &B);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: сложение матрицы с нулевыми элементами
START_TEST(test_sum_matrix_zero_elements) {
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

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);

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

// Тест: сложение матрицы с отрицательными значениями
START_TEST(test_sum_matrix_negative_values) {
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

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), OK);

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

// 1) NULL-указатели
START_TEST(test_sum_matrix_null_A) {
  matrix_t B, R;
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_sum_matrix(NULL, &B, &R), INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_null_B) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_sum_matrix(&A, NULL, &R), INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_sum_matrix_null_result) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_sum_matrix(&A, &B, NULL), INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_invalid_dims) {
  matrix_t A = {0}, B = {0}, R = {0};
  A.rows = -1;
  A.columns = 2;
  A.matrix = NULL;
  B.rows = 2;
  B.columns = 2;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), INCORRECT_MATRIX);

  A.rows = 2;
  A.columns = 0;
  A.matrix = NULL;
  B.rows = 2;
  B.columns = 2;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_sum_matrix_alloc_fail) {
  matrix_t A, B, R = {0};

  s21_create_matrix(1000000000, 1000000000, &A);
  s21_create_matrix(1000000000, 1000000000, &B);
  int res = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Проверяем ветку: A->rows <= 0 или A->columns <= 0
START_TEST(test_sum_matrix_A_invalid_dims) {
  matrix_t A = {.matrix = NULL, .rows = 0, .columns = 5};
  matrix_t B;
  s21_create_matrix(1, 1, &B);
  matrix_t R = {0};
  int res = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&B);
}
END_TEST

// Проверяем ветку: B->rows <= 0 или B->columns <= 0
START_TEST(test_sum_matrix_B_invalid_dims) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);
  matrix_t B = {.matrix = NULL, .rows = -3, .columns = 2};
  matrix_t R = {0};
  int res = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
}
END_TEST

// Тест: A.rows == 0 → ERR_INCORRECT
START_TEST(test_sum_matrix_A_zero_rows) {
  matrix_t A, B, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), OK);
  A.rows = 0;
  int res = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  // результат обязателен обнулять
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// Тест: B.columns < 0 → ERR_INCORRECT
START_TEST(test_sum_matrix_B_negative_columns) {
  matrix_t A, B, R = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &A), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &B), OK);
  B.columns = -3;
  int res = s21_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  ck_assert_ptr_null(R.matrix);
  ck_assert_int_eq(R.rows, 0);
  ck_assert_int_eq(R.columns, 0);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_sum_matrix_suite(void) {
  Suite *s = suite_create("s21_sum_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_sum_matrix_ok);
  tcase_add_test(tc, test_sum_matrix_invalid_size);
  tcase_add_test(tc, test_sum_matrix_zero_elements);
  tcase_add_test(tc, test_sum_matrix_negative_values);
  tcase_add_test(tc, test_sum_matrix_null_A);
  tcase_add_test(tc, test_sum_matrix_null_B);
  tcase_add_test(tc, test_sum_matrix_null_result);
  tcase_add_test(tc, test_sum_matrix_invalid_dims);
  tcase_add_test(tc, test_sum_matrix_alloc_fail);
  tcase_add_test(tc, test_sum_matrix_A_invalid_dims);
  tcase_add_test(tc, test_sum_matrix_B_invalid_dims);
  tcase_add_test(tc, test_sum_matrix_A_zero_rows);
  tcase_add_test(tc, test_sum_matrix_B_negative_columns);

  suite_add_tcase(s, tc);
  return s;
}