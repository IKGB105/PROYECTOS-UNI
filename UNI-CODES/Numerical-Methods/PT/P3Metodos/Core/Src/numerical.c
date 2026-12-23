#include "numerical.h"
#include <math.h>

double v_of_t(double t) {
    return -1.8708 * sin(2.0 * t) + 2.0 * sin(1.8708 * t);
}

double v2_of_t(double t) {
    double v = v_of_t(t);
    return v * v;
}

double simpson_composite(double (*f)(double), double a, double b, int n) {
    if (n <= 0) return 0.0;
    if (n % 2 != 0) n++; // make even
    double h = (b - a) / n;
    double s = f(a) + f(b);
    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (i % 2 == 0) s += 2.0 * f(x);
        else s += 4.0 * f(x);
    }
    return s * h / 3.0;
}

double ralston_solve(double (*f)(double,double), double t0, double tf, double y0, int steps) {
    if (steps <= 0) return y0;
    double h = (tf - t0) / steps;
    double t = t0;
    double y = y0;
    for (int i = 0; i < steps; i++) {
        double k1 = f(t, y);
        double k2 = f(t + 3.0*h/4.0, y + 3.0*h/4.0 * k1);
        y = y + h * (k1/3.0 + 2.0*k2/3.0);
        t += h;
    }
    return y;
}
