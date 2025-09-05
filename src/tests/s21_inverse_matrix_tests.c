#include "../s21_matrix_test.h"

START_TEST(invalid_matrix) {
  matrix_t matrix;
  matrix_t result;

  matrix.rows = -1;
  matrix.columns = 100;

  int inverse_status = s21_inverse_matrix(&matrix, &result);

  ck_assert_int_eq(inverse_status, INCORRECT_MATRIX);
}
END_TEST

START_TEST(calc_error) {
  matrix_t matrix;
  matrix_t result;

  int creation_status = s21_create_matrix(3, 4, &matrix);

  int inverse_status = s21_inverse_matrix(&matrix, &result);

  ck_assert_int_eq(creation_status, OK);
  ck_assert_int_eq(inverse_status, CALCULATION_ERROR);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(martix_1_x_1_calc_error) {
  matrix_t matrix;
  matrix_t result;

  int creations_status = s21_create_matrix(1, 1, &matrix);

  matrix.matrix[0][0] = 0;

  int inverse_status = s21_inverse_matrix(&matrix, &result);

  ck_assert_int_eq(creations_status, OK);
  ck_assert_int_eq(inverse_status, CALCULATION_ERROR);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(determinant_zero_calc_error) {
  matrix_t matrix;
  matrix_t result;

  int creation_status = s21_create_matrix(3, 3, &matrix);

  for (int i = 0; i < matrix.rows; i++) {
    for (int j = 0; j < matrix.columns; j++) {
      matrix.matrix[i][j] = j + 1;
    }
  }

  int inverse_status = s21_inverse_matrix(&matrix, &result);

  ck_assert_int_eq(creation_status, OK);
  ck_assert_int_eq(inverse_status, CALCULATION_ERROR);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(right_values) {
  matrix_t matrix;
  matrix_t result;

  int creation_status = s21_create_matrix(3, 3, &matrix);

  matrix.matrix[0][0] = 2;
  matrix.matrix[0][1] = 5;
  matrix.matrix[0][2] = 7;
  matrix.matrix[1][0] = 6;
  matrix.matrix[1][1] = 3;
  matrix.matrix[1][2] = 4;
  matrix.matrix[2][0] = 5;
  matrix.matrix[2][1] = -2;
  matrix.matrix[2][2] = -3;

  int inverse_status = s21_inverse_matrix(&matrix, &result);

  ck_assert_int_eq(creation_status, OK);
  ck_assert_int_eq(inverse_status, OK);

  s21_remove_matrix(&matrix);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_inverse_matrix_tests() {
  Suite *s = suite_create("s21_inverse_matrix_tests");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, invalid_matrix);
  tcase_add_test(tc_core, calc_error);
  tcase_add_test(tc_core, martix_1_x_1_calc_error);
  tcase_add_test(tc_core, determinant_zero_calc_error);
  tcase_add_test(tc_core, right_values);

  suite_add_tcase(s, tc_core);

  return s;
}