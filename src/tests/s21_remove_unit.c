#include "s21_matrix_check.h"

#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Тест: успешное удаление матрицы
START_TEST(test_remove_matrix_ok) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  ck_assert_ptr_nonnull(A.matrix);

  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
}
END_TEST

// Тест: удаление NULL-указателя
START_TEST(test_remove_matrix_null_pointer) {
  matrix_t A = {0};

  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
}
END_TEST

// Тест: удаление неинициализированной матрицы (пустой)
START_TEST(test_remove_matrix_empty) {
  matrix_t A = {0};

  s21_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
}
END_TEST

Suite *s21_remove_suite(void) {
  Suite *s = suite_create("s21_remove_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_remove_matrix_ok);
  tcase_add_test(tc, test_remove_matrix_null_pointer);
  tcase_add_test(tc, test_remove_matrix_empty);

  suite_add_tcase(s, tc);
  return s;
}