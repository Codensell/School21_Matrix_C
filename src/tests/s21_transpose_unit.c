#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: транспонирование квадратной матрицы
START_TEST(test_transpose_square_matrix) {
  matrix_t A, result = {0};
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 9.0;

  ck_assert_int_eq(s21_transpose(&A, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 1.0);
  ck_assert_double_eq(result.matrix[1][0], 2.0);
  ck_assert_double_eq(result.matrix[2][0], 3.0);

  ck_assert_double_eq(result.matrix[0][1], 4.0);
  ck_assert_double_eq(result.matrix[1][1], 5.0);
  ck_assert_double_eq(result.matrix[2][1], 6.0);

  ck_assert_double_eq(result.matrix[0][2], 7.0);
  ck_assert_double_eq(result.matrix[1][2], 8.0);
  ck_assert_double_eq(result.matrix[2][2], 9.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: транспонирование прямоугольной матрицы
START_TEST(test_transpose_rectangular_matrix) {
  matrix_t A, result = {0};
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  ck_assert_int_eq(s21_transpose(&A, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 1.0);
  ck_assert_double_eq(result.matrix[0][1], 4.0);
  ck_assert_double_eq(result.matrix[1][0], 2.0);
  ck_assert_double_eq(result.matrix[1][1], 5.0);
  ck_assert_double_eq(result.matrix[2][0], 3.0);
  ck_assert_double_eq(result.matrix[2][1], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: транспонирование матрицы с нулевыми элементами
START_TEST(test_transpose_zero_elements) {
  matrix_t A, result = {0};
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 0.0;
  A.matrix[0][1] = 0.0;
  A.matrix[0][2] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 0.0;
  A.matrix[1][2] = 0.0;
  A.matrix[2][0] = 0.0;
  A.matrix[2][1] = 0.0;
  A.matrix[2][2] = 0.0;

  ck_assert_int_eq(s21_transpose(&A, &result), OK);

  ck_assert_double_eq(result.matrix[0][0], 0.0);
  ck_assert_double_eq(result.matrix[1][0], 0.0);
  ck_assert_double_eq(result.matrix[2][0], 0.0);

  ck_assert_double_eq(result.matrix[0][1], 0.0);
  ck_assert_double_eq(result.matrix[1][1], 0.0);
  ck_assert_double_eq(result.matrix[2][1], 0.0);

  ck_assert_double_eq(result.matrix[0][2], 0.0);
  ck_assert_double_eq(result.matrix[1][2], 0.0);
  ck_assert_double_eq(result.matrix[2][2], 0.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: транспонирование матрицы с отрицательными значениями
START_TEST(test_transpose_negative_values) {
  matrix_t A, result = {0};
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0;
  A.matrix[2][1] = -8.0;
  A.matrix[2][2] = -9.0;

  ck_assert_int_eq(s21_transpose(&A, &result), OK);

  printf("A[1][0] = %lf\n", A.matrix[1][0]);
  printf("A[0][1] = %lf\n", A.matrix[0][1]);
  printf("result[1][0] = %lf\n", result.matrix[1][0]);

  ck_assert_double_eq(result.matrix[0][0], -1.0);
  ck_assert_double_eq(result.matrix[0][1], -4.0);
  ck_assert_double_eq(result.matrix[0][2], -7.0);

  ck_assert_double_eq(result.matrix[1][0], -2.0);
  ck_assert_double_eq(result.matrix[1][1], -5.0);
  ck_assert_double_eq(result.matrix[1][2], -8.0);

  ck_assert_double_eq(result.matrix[2][0], -3.0);
  ck_assert_double_eq(result.matrix[2][1], -6.0);
  ck_assert_double_eq(result.matrix[2][2], -9.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// Тест: некорректный указатель на матрицу
START_TEST(test_transpose_null_pointer) {
  matrix_t *A = NULL;
  matrix_t result = {0};

  ck_assert_int_eq(s21_transpose(A, &result), INCORRECT_MATRIX);
}
END_TEST

Suite *s21_transpose_suite(void) {
  Suite *s = suite_create("s21_transpose");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_transpose_square_matrix);
  tcase_add_test(tc, test_transpose_rectangular_matrix);
  tcase_add_test(tc, test_transpose_zero_elements);
  tcase_add_test(tc, test_transpose_negative_values);
  tcase_add_test(tc, test_transpose_null_pointer);

  suite_add_tcase(s, tc);
  return s;
}