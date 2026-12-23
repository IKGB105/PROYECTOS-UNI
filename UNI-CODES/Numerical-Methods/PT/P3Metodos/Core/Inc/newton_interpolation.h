#ifndef NEWTON_INTERPOLATION_H
#define NEWTON_INTERPOLATION_H

#include <stddef.h>

typedef struct {
    float *t_values;
    float *y_values;
    float *divided_diff;
    size_t num_points;
    size_t original_num;
} NewtonInterpolator;

void Newton_Init_Subsampled(NewtonInterpolator *interp, size_t sample_num);
float Newton_Evaluate(const NewtonInterpolator *interp, float t);
void Newton_Free(NewtonInterpolator *interp);
const char *Newton_GetTransferFunction(void);

#endif