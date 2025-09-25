#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || rows < 1 || columns < 1) {
    matrix_status = INCORRECT_MATRIX;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix == NULL) {
      matrix_status = INCORRECT_MATRIX;
    }
  }
  if (!matrix_status) {
    for (int i = 0; i < rows; i++) {
      result->matrix[i] = (double *)calloc(columns, sizeof(double *));
      if (result->matrix[i] == NULL) {
        matrix_status = INCORRECT_MATRIX;
      }
    }
  }
  return matrix_status;
}

void s21_remove_matrix(matrix_t *A) {
  if (A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
  }
  free(A->matrix);
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int equality_status = SUCCESS;
  if (valid_matrix(A) || valid_matrix(B)) {
    equality_status = FAILURE;
  } else if ((A->rows != B->rows) || (A->columns != B->columns)) {
    equality_status = FAILURE;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (modulus(A->matrix[i][j] - B->matrix[i][j]) > 1e-7) {
          equality_status = FAILURE;
        }
      }
    }
  }
  return equality_status;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || valid_matrix(A) || valid_matrix(B)) {
    matrix_status = INCORRECT_MATRIX;
  }
  if (!matrix_status && size_equallity_check(A, B) != 0) {
    matrix_status = size_equallity_check(A, B);
  }
  if (!matrix_status) {
    s21_create_matrix(A->rows, A->columns, result);

    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  }
  return matrix_status;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || valid_matrix(A) || valid_matrix(B)) {
    matrix_status = INCORRECT_MATRIX;
  }
  if (!matrix_status && size_equallity_check(A, B) != 0) {
    matrix_status = size_equallity_check(A, B);
  }
  if (!matrix_status) {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  }
  return matrix_status;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || valid_matrix(A)) {
    matrix_status = INCORRECT_MATRIX;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  return matrix_status;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || valid_matrix(A) || valid_matrix(B)) {
    matrix_status = INCORRECT_MATRIX;
  } else if (A->rows != B->columns) {
    matrix_status = CALCULATION_ERROR;
  } else {
    s21_create_matrix(A->rows, B->columns, result);
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = matrix_multiplication(A, B, i, j);
      }
    }
  }
  return matrix_status;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int matrix_status = OK;
  if (result == NULL || A == NULL || A->rows < 1 || A->columns < 1 ||
      A->matrix == NULL) {
    matrix_status = INCORRECT_MATRIX;
  } else {
    s21_create_matrix(A->columns, A->rows, result);
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  }
  return matrix_status;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int matrix_status = OK;
  int sign = 1;
  if (result == NULL || A == NULL || A->rows < 1 || A->columns < 1 ||
      A->matrix == NULL) {
    matrix_status = INCORRECT_MATRIX;
  }
  if (!matrix_status && (A->rows != A->columns)) {
    matrix_status = CALCULATION_ERROR;
  } else if (!matrix_status && A->rows == 1 && A->columns == 1) {
    matrix_status = s21_create_matrix(A->rows, A->columns, result);
    result->matrix[0][0] = 1;
  } else if (!matrix_status) {
    matrix_t sub_matrix = {NULL, A->rows - 1, A->columns - 1};
    s21_create_matrix(A->rows - 1, A->columns - 1, &sub_matrix);

    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        ((i + j) % 2 == 0) ? (sign = 1) : (sign = -1);
        matrix_minor(A, &sub_matrix, i, j);
        double minor = 0;
        s21_determinant(&sub_matrix, &minor);
        result->matrix[i][j] = minor * sign;
      }
    }
    s21_remove_matrix(&sub_matrix);
  }
  return matrix_status;
}

int s21_determinant(matrix_t *A, double *result) {
  int matrix_status = OK;
  int sign = 1;
  if (result == NULL || A == NULL || A->rows < 1 || A->columns < 1 ||
      A->matrix == NULL) {
    matrix_status = INCORRECT_MATRIX;
  } else {
    *result = 0;
  }
  if (!matrix_status && A->rows != A->columns) {
    matrix_status = CALCULATION_ERROR;
  }
  if (!matrix_status) {
    if (A->rows == 1 && A->columns == 1) {
      *result = A->matrix[0][0];
    } else if (A->rows == 2 && A->columns == 2) {
      *result = (A->matrix[0][0] * A->matrix[1][1]) -
                (A->matrix[0][1] * A->matrix[1][0]);
    } else {
      matrix_t B = {NULL, A->rows - 1, A->columns - 1};
      matrix_status = s21_create_matrix(A->rows - 1, A->columns - 1, &B);
      for (int j = 0; !matrix_status && j < A->columns; j++) {
        (j % 2 == 0) ? (sign = 1) : (sign = -1);
        matrix_minor(A, &B, 0, j);

        double recurse_result = 0;
        s21_determinant(&B, &recurse_result);
        *result += sign * A->matrix[0][j] * recurse_result;
      }
      s21_remove_matrix(&B);
    }
  }
  return matrix_status;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int matrix_status = OK;
  double determinant = 0;
  if (result == NULL || A == NULL || A->rows < 1 || A->columns < 1 ||
      A->matrix == NULL) {
    matrix_status = INCORRECT_MATRIX;
  }
  if (!matrix_status && A->rows != A->columns) {
    matrix_status = CALCULATION_ERROR;
  }
  s21_determinant(A, &determinant);
  if (!matrix_status && determinant == 0) {
    matrix_status = CALCULATION_ERROR;
  } else if (!matrix_status && A->rows == 1 && A->columns == 1) {
    matrix_status = s21_create_matrix(A->rows, A->columns, result);
    result->matrix[0][0] = 1 / A->matrix[0][0];
  } else if (!matrix_status) {
    matrix_t result1 = {NULL, A->rows, A->columns};
    matrix_t result2 = {NULL, A->rows, A->columns};

    s21_calc_complements(A, &result1);
    s21_transpose(&result1, &result2);

    s21_mult_number(&result2, (double)(1 / determinant), result);

    s21_remove_matrix(&result1);
    s21_remove_matrix(&result2);
  }
  return matrix_status;
}