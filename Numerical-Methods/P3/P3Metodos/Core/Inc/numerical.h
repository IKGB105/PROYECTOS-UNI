#ifndef NUMERICAL_H
#define NUMERICAL_H

#include <stdint.h>

/* Simpson composite integration of function f on [a,b] with n even intervals */
double simpson_composite(double (*f)(double), double a, double b, int n);

/* Ralston 2-stage explicit Runge-Kutta solver for y' = f(t,y) */
double ralston_solve(double (*f)(double,double), double t0, double tf, double y0, int steps);

/* Example function v(t) used by the project (user formula) */
double v_of_t(double t);

/* Square function used for integral of v^2 */
double v2_of_t(double t);

#endif // NUMERICAL_H
