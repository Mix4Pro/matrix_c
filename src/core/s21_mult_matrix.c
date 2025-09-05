#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return INCORRECT_MATRIX;

  if (A->columns != B->rows) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      int temp = 0;
      for (int k = 0; k < B->rows; k++) {
        temp += A->matrix[i][k] * B->matrix[k][j];
      }
      result->matrix[i][j] = temp;
    }
  }

  return creation_status;
}

// 1 2 3  1 3 6
// 4 5 6  7 8 9
// 7 8 9  2 4 5