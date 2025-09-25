#include "s21_matrix.h"

double modulus(double number) {
  if (number < 0) {
    number *= -1;
  }
  return number;
}

double matrix_multiplication(matrix_t *A, matrix_t *B, int i, int j) {
  double result = 0;

  for (int k = 0; k < A->columns; k++) {
    result += A->matrix[i][k] * B->matrix[k][j];
  }

  return result;
}

double size_equallity_check(matrix_t *A, matrix_t *B) {
  double result = 0;
  if ((A->columns != B->columns) || (A->rows != B->rows)) {
    result = CALCULATION_ERROR;
  }
  return result;
}

void matrix_minor(matrix_t *A, matrix_t *B, int i, int j) {
  for (int k = 0; k < B->rows; k++) {
    for (int n = 0; n < B->columns; n++) {
      B->matrix[k][n] = A->matrix[k + (i <= k)][n + (j <= n)];
    }
  }
}

int valid_matrix(matrix_t *A) {
  int matrix_status = OK;
  if (A == NULL || A->rows < 1 || A->columns < 1 || A->matrix == NULL) {
    matrix_status = INCORRECT_MATRIX;
  }
  return matrix_status;
}