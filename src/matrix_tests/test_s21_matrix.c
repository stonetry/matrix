#include <check.h>

#include "matrix_tests.h"

#define S21_OK 0
#define S21_NOT_CORRECT_MATRIX 1
#define S21_CALCULATION_ERROR 2
#define EPSILON 1e-9

void s21_init_matrix(matrix_t *matrix) {
  matrix->rows = 0;
  matrix->columns = 0;
  matrix->matrix = NULL;
}

START_TEST(test_create_matrix_success) {
  matrix_t result;
  int rows = 3, columns = 4;

  int code = s21_create_matrix(rows, columns, &result);
  ck_assert_int_eq(code, S21_OK);

  ck_assert_int_eq(result.rows, rows);
  ck_assert_int_eq(result.columns, columns);

  ck_assert_ptr_nonnull(result.matrix);
  for (int i = 0; i < rows; i++) {
    ck_assert_ptr_nonnull(result.matrix[i]);
  }

  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_create_matrix_null_result) {
  int code = s21_create_matrix(3, 3, NULL);
  ck_assert_int_eq(code, S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_create_matrix_invalid_size_zero_rows) {
  matrix_t result;
  int code = s21_create_matrix(0, 3, &result);
  ck_assert_int_eq(code, S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_create_matrix_invalid_size_zero_columns) {
  matrix_t result;
  int code = s21_create_matrix(3, 0, &result);
  ck_assert_int_eq(code, S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_create_matrix_invalid_size_negative) {
  matrix_t result;
  int code = s21_create_matrix(-1, -5, &result);
  ck_assert_int_eq(code, S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_create_remove_matrix) {
  matrix_t A;
  int res = s21_create_matrix(3, 3, &A);
  ck_assert_int_eq(res, S21_OK);
  ck_assert_int_eq(A.rows, 3);
  ck_assert_int_eq(A.columns, 3);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_matrix_invalid) {
  matrix_t A;
  ck_assert_int_eq(s21_create_matrix(0, 3, &A), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -1, &A), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_eq_matrix) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 1.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

  B.matrix[0][0] = 2.0;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_diff_size) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_epsilon) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0000001;
  B.matrix[0][0] = 1.0000002;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), 1);

  A.matrix[0][0] = 1.001;
  B.matrix[0][0] = 1.002;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), 0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[1][1] = 2.0;
  B.matrix[0][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &C), S21_OK);
  ck_assert_double_eq(C.matrix[0][0], 4.0);
  ck_assert_double_eq(C.matrix[1][1], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_sum_matrix_diff_size) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &C), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 5.0;
  A.matrix[1][1] = 6.0;
  B.matrix[0][0] = 2.0;
  B.matrix[1][1] = 3.0;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &C), S21_OK);
  ck_assert_double_eq(C.matrix[0][0], 3.0);
  ck_assert_double_eq(C.matrix[1][1], 3.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_sub_matrix_diff_size) {
  matrix_t A, B, C;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &C), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_number) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 2.0;
  A.matrix[1][1] = 3.0;

  ck_assert_int_eq(s21_mult_number(&A, 2.0, &C), S21_OK);
  ck_assert_double_eq(C.matrix[0][0], 4.0);
  ck_assert_double_eq(C.matrix[1][1], 6.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_mult_matrix) {
  matrix_t A, B, C;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i + j;
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 2; j++) {
      B.matrix[i][j] = i - j;
    }
  }

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &C), S21_OK);

  ck_assert_double_eq(C.matrix[0][0], 5.0);
  ck_assert_double_eq(C.matrix[1][1], 2.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_mult_matrix_invalid) {
  matrix_t A, B, C;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &C), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_transpose) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][1] = 1.0;
  A.matrix[1][2] = 2.0;

  ck_assert_int_eq(s21_transpose(&A, &C), S21_OK);
  ck_assert_double_eq(C.matrix[1][0], 1.0);
  ck_assert_double_eq(C.matrix[2][1], 2.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_determinant) {
  matrix_t A;
  double det;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_determinant(&A, &det), S21_OK);
  ck_assert_double_eq(det, -2.0);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_1x1) {
  matrix_t A;
  double det;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  ck_assert_int_eq(s21_determinant(&A, &det), S21_OK);
  ck_assert_double_eq(det, 5.0);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_not_square) {
  matrix_t A;
  double det;
  s21_create_matrix(2, 3, &A);

  ck_assert_int_eq(s21_determinant(&A, &det), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements) {
  matrix_t A, C;
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;

  ck_assert_int_eq(s21_calc_complements(&A, &C), S21_OK);

  ck_assert_double_eq_tol(C.matrix[0][0], 0.0, EPSILON);
  ck_assert_double_eq_tol(C.matrix[0][1], 10.0, EPSILON);

  ck_assert_double_eq_tol(C.matrix[1][0], 4.0, EPSILON);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_calc_complements_not_square) {
  matrix_t A, C;
  s21_create_matrix(2, 3, &A);

  ck_assert_int_eq(s21_calc_complements(&A, &C), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;

  ck_assert_int_eq(s21_inverse_matrix(&A, &C), S21_OK);
  ck_assert_double_eq_tol(C.matrix[0][0], 0.6, EPSILON);
  ck_assert_double_eq_tol(C.matrix[0][1], -0.7, EPSILON);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
}
END_TEST

START_TEST(test_inverse_matrix_singular) {
  matrix_t A, C;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_inverse_matrix(&A, &C), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(create_matrix_fail) {
  matrix_t m;

  ck_assert_int_eq(s21_create_matrix(0, 5, &m), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(5, -1, &m), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(determinant_3x3) {
  matrix_t m;
  s21_create_matrix(3, 3, &m);
  double det = 0;

  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[0][2] = 3;
  m.matrix[1][0] = 4;
  m.matrix[1][1] = 5;
  m.matrix[1][2] = 6;
  m.matrix[2][0] = 7;
  m.matrix[2][1] = 8;
  m.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&m, &det), S21_OK);
  ck_assert_double_eq_tol(det, 0.0, 1e-6);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(complements_1x1) {
  matrix_t m, res;
  s21_create_matrix(1, 1, &m);
  m.matrix[0][0] = 5;

  ck_assert_int_eq(s21_calc_complements(&m, &res), S21_OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&m);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(complements_3x3) {
  matrix_t m, res;
  s21_create_matrix(3, 3, &m);

  double values[3][3] = {{1, 2, 3}, {0, 4, 2}, {5, 2, 1}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m.matrix[i][j] = values[i][j];

  ck_assert_int_eq(s21_calc_complements(&m, &res), S21_OK);

  ck_assert_double_eq_tol(res.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(res.matrix[1][1], -14.0, 1e-6);

  s21_remove_matrix(&m);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(inverse_1x1) {
  matrix_t m, res;
  s21_create_matrix(1, 1, &m);
  m.matrix[0][0] = 5;

  ck_assert_int_eq(s21_inverse_matrix(&m, &res), S21_OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 0.2, 1e-6);

  s21_remove_matrix(&m);
  s21_remove_matrix(&res);
}
END_TEST
START_TEST(test_calc_complements_null) {
  matrix_t *A = NULL;
  matrix_t result;
  ck_assert_int_eq(s21_calc_complements(A, &result), S21_NOT_CORRECT_MATRIX);

  matrix_t B;
  B.matrix = NULL;
  B.rows = 2;
  B.columns = 2;
  ck_assert_int_eq(s21_calc_complements(&B, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(inverse_singular) {
  matrix_t m, res;
  s21_create_matrix(3, 3, &m);

  double values[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m.matrix[i][j] = values[i][j];

  ck_assert_int_eq(s21_inverse_matrix(&m, &res), S21_CALCULATION_ERROR);

  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_create_matrix_invalid_size) {
  matrix_t result;

  ck_assert_int_eq(s21_create_matrix(0, 5, &result), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(5, -1, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_create_matrix(2, 2, NULL), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_null_parameters_transpose) {
  matrix_t A, result;

  s21_init_matrix(&A);
  s21_init_matrix(&result);

  ck_assert_int_eq(s21_transpose(NULL, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_transpose(&A, NULL), S21_NOT_CORRECT_MATRIX);

  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  ck_assert_int_eq(s21_transpose(&A, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_invalid_dimensions_transpose) {
  matrix_t A, result;

  s21_init_matrix(&A);
  s21_init_matrix(&result);

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_transpose(&A, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_transpose(&A, &result), S21_NOT_CORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_valid_transpose) {
  matrix_t A, result;

  ck_assert_int_eq(s21_create_matrix(2, 3, &A), S21_OK);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  ck_assert_int_eq(s21_transpose(&A, &result), S21_OK);

  ck_assert_int_eq(result.rows, 3);
  ck_assert_int_eq(result.columns, 2);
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

START_TEST(test_null_parameters_sum) {
  matrix_t A, B, result;

  s21_init_matrix(&A);
  s21_init_matrix(&B);
  s21_init_matrix(&result);

  ck_assert_int_eq(s21_sum_matrix(NULL, &B, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_sum_matrix(&A, NULL, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, NULL), S21_NOT_CORRECT_MATRIX);

  A.rows = 2;
  A.columns = 3;
  A.matrix = NULL;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 2;
  A.columns = 3;
  A.matrix = (double **)calloc(2, sizeof(double *));
  B.rows = 2;
  B.columns = 3;
  B.matrix = NULL;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  for (int i = 0; i < 2; i++) {
    free(A.matrix[i]);
  }
  free(A.matrix);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_invalid_dimensions_sum) {
  matrix_t A, B, result;

  s21_init_matrix(&A);
  s21_init_matrix(&B);
  s21_init_matrix(&result);

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 0;
  B.columns = 5;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 5;
  B.columns = 0;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST
START_TEST(test_different_dimensions_sum) {
  matrix_t A, B, result;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 3, &B);
  s21_init_matrix(&result);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 4, &B);
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_valid_sum) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), S21_OK);

  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 3);
  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      ck_assert_double_eq(result.matrix[i][j], A.matrix[i][j] + B.matrix[i][j]);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_null_parameters_sub) {
  matrix_t A, B, result;

  ck_assert_int_eq(s21_sub_matrix(NULL, &B, &result), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, NULL, &result), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, NULL), S21_NOT_CORRECT_MATRIX);

  A.matrix = NULL;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.matrix = (double **)calloc(2, sizeof(double *));
  B.matrix = NULL;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  free(A.matrix);
}
END_TEST

START_TEST(test_invalid_dimensions_sub) {
  matrix_t A, B, result;

  A.matrix = NULL;
  B.matrix = NULL;

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 0;
  B.columns = 5;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 5;
  B.columns = 0;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_different_dimensions_sub) {
  matrix_t A, B, result;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 3, &B);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 4, &B);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_valid_sub) {
  matrix_t A, B, result;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = i + j + 1.0;
      B.matrix[i][j] = i - j - 1.0;
    }
  }

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &result), S21_OK);

  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 3);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      double expected = A.matrix[i][j] - B.matrix[i][j];
      ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_null_parameters_mult) {
  matrix_t A, result;

  ck_assert_int_eq(s21_mult_number(NULL, 2.0, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_mult_number(&A, 2.0, NULL), S21_NOT_CORRECT_MATRIX);

  A.matrix = NULL;
  ck_assert_int_eq(s21_mult_number(&A, 2.0, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_invalid_dimensions_mult) {
  matrix_t A, result;

  A.matrix = NULL;

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_mult_number(&A, 2.0, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_mult_number(&A, 2.0, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_valid_mult) {
  matrix_t A, result;

  s21_create_matrix(2, 3, &A);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = i + j + 1.0;
    }
  }

  double number = 2.0;
  ck_assert_int_eq(s21_mult_number(&A, number, &result), S21_OK);

  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 3);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      double expected = A.matrix[i][j] * number;
      ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_null_parameters_multiplication) {
  matrix_t A, B, result;

  ck_assert_int_eq(s21_mult_matrix(NULL, &B, &result), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, NULL, &result), S21_NOT_CORRECT_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, NULL), S21_NOT_CORRECT_MATRIX);

  A.matrix = NULL;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.matrix = (double **)calloc(2, sizeof(double *));
  B.matrix = NULL;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  free(A.matrix);
}
END_TEST

START_TEST(test_invalid_dimensions_multiplication) {
  matrix_t A, B, result;

  A.matrix = NULL;
  B.matrix = NULL;

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 0;
  B.columns = 5;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);

  B.rows = 5;
  B.columns = 0;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_incompatible_dimensions_multiplication) {
  matrix_t A, B, result;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(4, 3, &B);

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_valid_multiplication) {
  matrix_t A, B, result;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = i + j + 1.0;
    }
  }
  for (int i = 0; i < B.rows; i++) {
    for (int j = 0; j < B.columns; j++) {
      B.matrix[i][j] = i - j - 1.0;
    }
  }

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), S21_OK);

  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 2);

  for (int i = 0; i < result.rows; i++) {
    for (int j = 0; j < result.columns; j++) {
      double expected = 0.0;
      for (int k = 0; k < A.columns; k++) {
        expected += A.matrix[i][k] * B.matrix[k][j];
      }
      ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_valid_inverse) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_OK);

  ck_assert_double_eq_tol(result.matrix[0][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 1.5, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], -0.5, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_invalid_dimensions_inverse) {
  matrix_t A, result;

  A.rows = 0;
  A.columns = 5;
  A.matrix = NULL;
  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  A.matrix = NULL;
  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_NOT_CORRECT_MATRIX);

  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_null_parameters_inverse) {
  matrix_t A, result;

  ck_assert_int_eq(s21_inverse_matrix(NULL, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_inverse_matrix(&A, NULL), S21_NOT_CORRECT_MATRIX);

  A.matrix = NULL;
  ck_assert_int_eq(s21_inverse_matrix(&A, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_null_parameters_det) {
  matrix_t A;
  double det;

  s21_init_matrix(&A);

  ck_assert_int_eq(s21_determinant(NULL, &det), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_determinant(&A, NULL), S21_NOT_CORRECT_MATRIX);

  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_NOT_CORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_invalid_dimensions_det) {
  matrix_t A;
  double det;

  A.rows = 0;
  A.columns = 5;
  A.matrix = NULL;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  A.matrix = NULL;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_NOT_CORRECT_MATRIX);

  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_determinant(&A, &det), S21_CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_invalid_dimensions_creation) {
  matrix_t result;

  ck_assert_int_eq(s21_create_matrix(0, 5, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_create_matrix(5, 0, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_create_matrix(0, 0, &result), S21_NOT_CORRECT_MATRIX);
}
END_TEST

START_TEST(test_valid_creation) {
  matrix_t result;

  ck_assert_int_eq(s21_create_matrix(2, 3, &result), S21_OK);
  ck_assert_int_eq(result.rows, 2);
  ck_assert_int_eq(result.columns, 3);
  ck_assert_ptr_ne(result.matrix, NULL);

  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_null_parameters_сс) {
  matrix_t A, result;

  s21_init_matrix(&A);
  s21_init_matrix(&result);

  ck_assert_int_eq(s21_calc_complements(NULL, &result), S21_NOT_CORRECT_MATRIX);

  ck_assert_int_eq(s21_calc_complements(&A, NULL), S21_NOT_CORRECT_MATRIX);

  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  ck_assert_int_eq(s21_calc_complements(&A, &result), S21_NOT_CORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_invalid_dimensions_сс) {
  matrix_t A, result;

  s21_init_matrix(&A);
  s21_init_matrix(&result);

  A.rows = 0;
  A.columns = 5;
  ck_assert_int_eq(s21_calc_complements(&A, &result), S21_NOT_CORRECT_MATRIX);

  A.rows = 5;
  A.columns = 0;
  ck_assert_int_eq(s21_calc_complements(&A, &result), S21_NOT_CORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_incompatible_dimensions_cc) {
  matrix_t A, result;

  s21_create_matrix(2, 3, &A);

  ck_assert_int_eq(s21_calc_complements(&A, &result), S21_CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_matrix_suite(void) {
  Suite *s = suite_create("s21_matrix");
  TCase *tc_core = tcase_create("Core");
  TCase *tc_errors = tcase_create("Error cases");

  tcase_add_test(tc_core, test_create_matrix_success);
  tcase_add_test(tc_core, test_create_matrix_null_result);
  tcase_add_test(tc_core, test_create_matrix_invalid_size_zero_rows);
  tcase_add_test(tc_core, test_create_matrix_invalid_size_zero_columns);
  tcase_add_test(tc_core, test_create_matrix_invalid_size_negative);

  tcase_add_test(tc_core, test_create_remove_matrix);
  tcase_add_test(tc_core, test_eq_matrix);
  tcase_add_test(tc_core, test_sum_matrix);
  tcase_add_test(tc_core, test_sub_matrix);
  tcase_add_test(tc_core, test_mult_number);
  tcase_add_test(tc_core, test_mult_matrix);
  tcase_add_test(tc_core, test_transpose);
  tcase_add_test(tc_core, test_determinant);
  tcase_add_test(tc_core, test_determinant_1x1);
  tcase_add_test(tc_core, test_inverse_matrix);
  tcase_add_test(tc_core, test_eq_matrix_epsilon);
  tcase_add_test(tc_core, test_calc_complements_not_square);
  tcase_add_test(tc_core, test_calc_complements);
  tcase_add_test(tc_core, test_calc_complements_null);
  tcase_add_test(tc_core, inverse_singular);
  tcase_add_test(tc_core, test_create_matrix_invalid_size);

  tcase_add_test(tc_core, inverse_1x1);
  tcase_add_test(tc_core, complements_3x3);
  tcase_add_test(tc_core, complements_1x1);
  tcase_add_test(tc_core, determinant_3x3);
  tcase_add_test(tc_core, create_matrix_fail);

  tcase_add_test(tc_errors, test_create_matrix_invalid);
  tcase_add_test(tc_errors, test_eq_matrix_diff_size);
  tcase_add_test(tc_errors, test_sum_matrix_diff_size);
  tcase_add_test(tc_errors, test_sub_matrix_diff_size);
  tcase_add_test(tc_errors, test_mult_matrix_invalid);
  tcase_add_test(tc_errors, test_determinant_not_square);
  tcase_add_test(tc_errors, test_inverse_matrix_singular);

  tcase_add_test(tc_errors, test_null_parameters_transpose);
  tcase_add_test(tc_errors, test_valid_transpose);
  tcase_add_test(tc_errors, test_invalid_dimensions_transpose);

  tcase_add_test(tc_errors, test_different_dimensions_sum);
  tcase_add_test(tc_errors, test_valid_sum);
  tcase_add_test(tc_errors, test_invalid_dimensions_sum);
  tcase_add_test(tc_errors, test_null_parameters_sum);

  tcase_add_test(tc_errors, test_different_dimensions_sub);
  tcase_add_test(tc_errors, test_valid_sub);
  tcase_add_test(tc_errors, test_invalid_dimensions_sub);
  tcase_add_test(tc_errors, test_null_parameters_sub);

  tcase_add_test(tc_errors, test_null_parameters_mult);
  tcase_add_test(tc_errors, test_valid_mult);
  tcase_add_test(tc_errors, test_invalid_dimensions_mult);

  tcase_add_test(tc_errors, test_null_parameters_multiplication);
  tcase_add_test(tc_errors, test_valid_multiplication);
  tcase_add_test(tc_errors, test_invalid_dimensions_multiplication);
  tcase_add_test(tc_errors, test_incompatible_dimensions_multiplication);

  tcase_add_test(tc_errors, test_invalid_dimensions_inverse);
  tcase_add_test(tc_errors, test_null_parameters_inverse);
  tcase_add_test(tc_errors, test_valid_inverse);

  tcase_add_test(tc_errors, test_null_parameters_det);
  tcase_add_test(tc_errors, test_invalid_dimensions_det);

  tcase_add_test(tc_core, test_invalid_dimensions_creation);
  tcase_add_test(tc_core, test_valid_creation);

  tcase_add_test(tc_errors, test_null_parameters_сс);
  tcase_add_test(tc_errors, test_invalid_dimensions_сс);
  tcase_add_test(tc_errors, test_incompatible_dimensions_cc);

  suite_add_tcase(s, tc_core);
  suite_add_tcase(s, tc_errors);
  return s;
}

int main(void) {
  int failed;
  Suite *s = s21_matrix_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (failed == 0) ? 0 : 1;
}