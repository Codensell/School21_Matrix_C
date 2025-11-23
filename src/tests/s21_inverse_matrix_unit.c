#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

START_TEST(test_inverse_matrix_ok) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  matrix_t identity;
  s21_create_matrix(2, 2, &identity);
  s21_create_matrix(2, 2, &identity);
  identity.matrix[0][0] = 1;
  identity.matrix[0][1] = 0;
  identity.matrix[1][0] = 0;
  identity.matrix[1][1] = 1;

  matrix_t product;
  s21_create_matrix(2, 2, &product);

  s21_mult_matrix(&A, &result, &product);
  ck_assert_int_eq(s21_eq_matrix(&product, &identity), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&identity);
  s21_remove_matrix(&product);
}
END_TEST

// Det = 0
START_TEST(test_inverse_matrix_not_invertible) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_not_square) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, 2);  // или INCORRECT_MATRIX

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 2.0;

  int status = s21_inverse_matrix(&A, &result);

  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.5, 1e-7);  // 1 / 2.0 = 0.5

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_1x1_zero) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0.0;

  int status = s21_inverse_matrix(&A, &result);

  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
}
END_TEST

// NULL указатель на первую матрицу
START_TEST(test_inverse_matrix_null_matrix_A) {
  matrix_t result;
  s21_create_matrix(3, 3, &result);

  int res = s21_inverse_matrix(NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&result);
}
END_TEST

// NULL указатель на вторую матрицу
START_TEST(test_inverse_matrix_null_matrix_B) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  int res = s21_inverse_matrix(&A, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_calculate_complements) {
  matrix_t A, result, complements;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);
  s21_create_matrix(2, 2, &complements);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  int res = s21_calc_complements(&A, &complements);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&complements);
}
END_TEST

START_TEST(test_inverse_matrix_memory_allocation_error) {
  matrix_t A, result;
  ck_assert_int_eq(s21_create_matrix(-1, 2, &A), 1);
}
END_TEST

START_TEST(test_inverse_matrix_multiplication_check) {
  matrix_t A, result, product;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);
  s21_create_matrix(2, 2, &product);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_mult_matrix(&A, &result, &product);
  matrix_t identity;
  s21_create_matrix(2, 2, &identity);
  identity.matrix[0][0] = 1;
  identity.matrix[0][1] = 0;
  identity.matrix[1][0] = 0;
  identity.matrix[1][1] = 1;

  ck_assert_int_eq(s21_eq_matrix(&product, &identity), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&product);
  s21_remove_matrix(&identity);
}
END_TEST

START_TEST(test_inverse_matrix_reuse) {
  matrix_t A, result = {0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_transpose_fail) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  matrix_t bad;
  bad.rows = -1;
  bad.columns = -1;
  bad.matrix = NULL;

  matrix_t result;
  int res = s21_inverse_matrix(&bad, &result);
  ck_assert_int_eq(res, 2);
}
END_TEST

START_TEST(test_inverse_calc_fail) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  matrix_t result;
  int status = s21_inverse_matrix(&A, &result);

  ck_assert_int_eq(status, 0);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_inverse_matrix_suite(void) {
  Suite *s = suite_create("s21_inverse_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_inverse_matrix_ok);
  tcase_add_test(tc, test_inverse_matrix_not_invertible);
  tcase_add_test(tc, test_inverse_matrix_not_square);
  tcase_add_test(tc, test_inverse_matrix_null_matrix_A);
  tcase_add_test(tc, test_inverse_matrix_null_matrix_B);
  tcase_add_test(tc, test_inverse_matrix_calculate_complements);
  tcase_add_test(tc, test_inverse_matrix_memory_allocation_error);
  tcase_add_test(tc, test_inverse_matrix_multiplication_check);
  tcase_add_test(tc, test_inverse_matrix_reuse);
  tcase_add_test(tc, test_inverse_1x1);
  tcase_add_test(tc, test_inverse_1x1_zero);
  tcase_add_test(tc, test_inverse_transpose_fail);
  tcase_add_test(tc, test_inverse_calc_fail);
  suite_add_tcase(s, tc);
  return s;
}
