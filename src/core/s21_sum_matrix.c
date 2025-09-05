#include "../s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors(A, B)) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }

  return creation_status;
}