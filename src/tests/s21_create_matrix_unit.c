#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

START_TEST(test_create_1x1) {
  matrix_t m;
  int res = s21_create_matrix(1, 1, &m);

  ck_assert_int_eq(res, OK);
  ck_assert_ptr_nonnull(m.matrix);
  ck_assert_double_eq(m.matrix[0][0], 0.0);

  s21_remove_matrix(&m);
}
END_TEST

// Тест: корректное создание матрицы
START_TEST(test_create_ok) {
  matrix_t m;
  int res = s21_create_matrix(3, 3, &m);

  ck_assert_int_eq(res, OK);
  ck_assert_ptr_nonnull(m.matrix);

  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) ck_assert_double_eq(m.matrix[i][j], 0.0);

  s21_remove_matrix(&m);
}
END_TEST

// Тест: неправильные размеры
START_TEST(test_create_invalid_size) {
  matrix_t m;
  ck_assert_int_eq(s21_create_matrix(-1, 3, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, 0, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(0, 0, &m), INCORRECT_MATRIX);
}
END_TEST

// Тест: NULL-указатель
START_TEST(test_create_null_pointer) {
  int res = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

// 5. Ректангль 2×5
START_TEST(test_create_rectangular) {
  matrix_t m;
  ck_assert_int_eq(s21_create_matrix(2, 5, &m), OK);
  ck_assert_int_eq(m.rows, 2);
  ck_assert_int_eq(m.columns, 5);

  for (int i = 0; i < m.rows; i++)
    for (int j = 0; j < m.columns; j++)
      ck_assert_double_eq(m.matrix[i][j], 0.0);
  s21_remove_matrix(&m);
}
END_TEST

// 6. Проверка, что поля rows/columns выставляются и не остаются «старые»
START_TEST(test_create_overwrite_previous) {
  matrix_t m;

  ck_assert_int_eq(s21_create_matrix(3, 3, &m), OK);
  // потом сразу создаём в ту же структуру 1×4 (не вызывая remove)
  ck_assert_int_eq(s21_create_matrix(1, 4, &m), OK);
  ck_assert_int_eq(m.rows, 1);
  ck_assert_int_eq(m.columns, 4);

  for (int j = 0; j < 4; j++) ck_assert_double_eq(m.matrix[0][j], 0.0);
  s21_remove_matrix(&m);
}
END_TEST

// 7. После remove_matrix структура обнуляется
START_TEST(test_remove_clears_fields) {
  matrix_t m;
  ck_assert_int_eq(s21_create_matrix(2, 2, &m), OK);
  s21_remove_matrix(&m);

  ck_assert_ptr_null(m.matrix);
  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST

START_TEST(test_create_partial_alloc_fail) {
  matrix_t m;
  int res = s21_create_matrix(1000, 1000, &m);
  ck_assert_int_eq(res, EXIT_SUCCESS);
}
END_TEST

START_TEST(test_create_overflow_columns) {
  matrix_t m;
  size_t huge = SIZE_MAX / sizeof(double) + 1;
  ck_assert_int_eq(s21_create_matrix(1, huge, &m), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_create_overflow_rows) {
  matrix_t m;
  size_t huge = SIZE_MAX / sizeof(double *) + 1;
  ck_assert_int_eq(s21_create_matrix(huge, 1, &m), INCORRECT_MATRIX);
}
END_TEST

Suite *s21_create_suite(void) {
  Suite *s = suite_create("s21_create_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_create_1x1);
  tcase_add_test(tc, test_create_ok);
  tcase_add_test(tc, test_create_rectangular);
  tcase_add_test(tc, test_create_invalid_size);
  tcase_add_test(tc, test_create_null_pointer);
  tcase_add_test(tc, test_create_overwrite_previous);
  tcase_add_test(tc, test_remove_clears_fields);
  tcase_add_test(tc, test_create_overflow_rows);
  tcase_add_test(tc, test_create_overflow_columns);
  tcase_add_test(tc, test_create_partial_alloc_fail);

  suite_add_tcase(s, tc);
  return s;
}
