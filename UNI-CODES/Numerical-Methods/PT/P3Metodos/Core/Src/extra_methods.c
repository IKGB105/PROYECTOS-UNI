#include "extra_methods.h"

#include <math.h>

#define BISECTION_L 0.001
#define BISECTION_C 0.000001
#define BISECTION_QQ0 0.5
#define BISECTION_T 0.00002
#define BISECTION_A 0.0
#define BISECTION_B 100.0
#define BISECTION_SIG_FIG 4
#define BISECTION_MAX_ITER 50

double bisection_rlc_function(double resistance) {
    const double exponent = -(resistance / (2.0 * BISECTION_L)) * BISECTION_T;
    const double term = (1.0 / (BISECTION_L * BISECTION_C)) - pow(resistance / (2.0 * BISECTION_L), 2.0);

    if (term < 0.0) {
        return exp(exponent) - BISECTION_QQ0;
    }

    return exp(exponent) * cos(sqrt(term) * BISECTION_T) - BISECTION_QQ0;
}

bisection_result_t solve_bisection_rlc(void) {
    return solve_bisection_rlc_range(BISECTION_A, BISECTION_B);
}

bisection_result_t solve_bisection_rlc_range(double a, double b) {
    bisection_result_t result = {0};
    double fa = bisection_rlc_function(a);
    double fb = bisection_rlc_function(b);

    if (fa * fb >= 0.0) {
        return result;
    }

    const double tolerance = 0.5 * pow(10.0, 2.0 - BISECTION_SIG_FIG);
    double c = 0.0;
    double fc = 0.0;
    double error = 100.0;

    for (int i = 0; i < BISECTION_MAX_ITER; i++) {
        c = (a + b) / 2.0;
        fc = bisection_rlc_function(c);

        if (i > 0 && c != 0.0) {
            error = fabs((b - a) / c) * 100.0;
        } else {
            error = 100.0;
        }

        result.iterations = i + 1;
        result.root = c;
        result.residual = fc;
        result.error_percent = error;

        if (error <= tolerance || fabs(fc) < 1e-10) {
            result.converged = true;
            break;
        }

        if (fc * fa < 0.0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
    }

    (void)fb;
    return result;
}

static int find_pivot_row(double matrix[GJ_N][GJ_N + 1], int row) {
    int pivot = row;
    double max_value = fabs(matrix[row][row]);

    for (int i = row + 1; i < GJ_N; i++) {
        double value = fabs(matrix[i][row]);
        if (value > max_value) {
            max_value = value;
            pivot = i;
        }
    }

    return (max_value < 1e-12) ? -1 : pivot;
}

gauss_jordan_result_t solve_gauss_jordan_demo(void) {
    return solve_gauss_jordan_scaled(1.0);
}

gauss_jordan_result_t solve_gauss_jordan_scaled(double rhs_scale) {
    double matrix[GJ_N][GJ_N + 1] = {
        {10.0, -1.0,  2.0,  0.0,  0.0,  0.0, 14.0 * rhs_scale},
        {-1.0, 11.0, -1.0,  3.0,  0.0,  0.0, 30.0 * rhs_scale},
        { 2.0, -1.0, 10.0, -1.0,  0.0,  0.0, 26.0 * rhs_scale},
        { 0.0,  3.0, -1.0,  8.0, -2.0,  0.0, 25.0 * rhs_scale},
        { 0.0,  0.0,  0.0, -2.0,  6.0, -1.0, 16.0 * rhs_scale},
        { 0.0,  0.0,  0.0,  0.0, -1.0,  5.0, 25.0 * rhs_scale}
    };

    return solve_gauss_jordan_matrix(matrix);
}

gauss_jordan_result_t solve_gauss_jordan_matrix(const double matrix_in[GJ_N][GJ_N + 1]) {
    gauss_jordan_result_t result = {0};
    double matrix[GJ_N][GJ_N + 1];
    for (int i = 0; i < GJ_N; i++) {
        for (int j = 0; j < GJ_N + 1; j++) {
            matrix[i][j] = matrix_in[i][j];
        }
    }

    for (int col = 0; col < GJ_N; col++) {
        int pivot = find_pivot_row(matrix, col);
        if (pivot < 0) {
            return result;
        }

        if (pivot != col) {
            for (int j = 0; j < GJ_N + 1; j++) {
                double temp = matrix[col][j];
                matrix[col][j] = matrix[pivot][j];
                matrix[pivot][j] = temp;
            }
        }

        double pivot_value = matrix[col][col];
        for (int j = 0; j < GJ_N + 1; j++) {
            matrix[col][j] /= pivot_value;
        }

        for (int row = 0; row < GJ_N; row++) {
            if (row == col) {
                continue;
            }

            double factor = matrix[row][col];
            for (int j = 0; j < GJ_N + 1; j++) {
                matrix[row][j] -= factor * matrix[col][j];
            }
        }
    }

    for (int i = 0; i < GJ_N; i++) {
        result.currents[i] = matrix[i][GJ_N];
    }

    result.converged = true;
    return result;
}