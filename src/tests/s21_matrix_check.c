#include "s21_matrix_check.h"

#include "../s21_matrix.h"

int main(void) {
  int failed = 0;
  Suite *s[] = {
      s21_create_suite(),           s21_remove_suite(),
      s21_calc_complements_suite(), s21_determinant_suite(),
      s21_eq_matrix_suite(),        s21_inverse_matrix_suite(),
      s21_mult_matrix_suite(),      s21_mult_number_suite(),
      s21_sub_matrix_suite(),       s21_sum_matrix_suite(),
      s21_transpose_suite(),        NULL,
  };

  for (int i = 0; s[i] != NULL; ++i) {
    SRunner *sr = srunner_create(s[i]);
    srunner_run_all(sr, CK_NORMAL);
    failed += srunner_ntests_failed(sr);
    srunner_free(sr);
  }

  return (failed == 0) ? 0 : 1;
}
