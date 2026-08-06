#ifndef EXTRA_METHODS_H
#define EXTRA_METHODS_H

#include <stdbool.h>

#define GJ_N 6

typedef struct {
    double root;
    double residual;
    double error_percent;
    int iterations;
    bool converged;
} bisection_result_t;

typedef struct {
    double currents[GJ_N];
    bool converged;
} gauss_jordan_result_t;

double bisection_rlc_function(double resistance);
bisection_result_t solve_bisection_rlc(void);
bisection_result_t solve_bisection_rlc_range(double a, double b);
gauss_jordan_result_t solve_gauss_jordan_demo(void);
gauss_jordan_result_t solve_gauss_jordan_scaled(double rhs_scale);
gauss_jordan_result_t solve_gauss_jordan_matrix(const double matrix_in[GJ_N][GJ_N + 1]);

#endif