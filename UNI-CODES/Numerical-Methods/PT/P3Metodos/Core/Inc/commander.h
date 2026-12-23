#ifndef COMMANDER_H
#define COMMANDER_H

#include <stdint.h>
#include "extra_methods.h"

typedef enum {
    METHOD_SIMPSON = 0,
    METHOD_RALSTON = 1,
    METHOD_NEWTON = 2,
    METHOD_BISECTION = 3,
    METHOD_GAUSSJORDAN = 4
} calc_method_t;

typedef enum { VIEW_RESULT = 0, VIEW_GRAPH = 1 } calc_view_t;

typedef struct {
    calc_method_t method;
    calc_view_t view;
    float amplitude;
    float y0; // initial condition for Ralston
    float ralston_h;
    float ralston_tf;
    uint16_t newton_points;
    float newton_t_query;
    float bisection_a;
    float bisection_b;
    float gauss_rhs_scale;
    double gauss_matrix[GJ_N][GJ_N + 1];
    uint8_t gauss_matrix_custom;
    uint8_t menu_request;
    uint8_t new_data;
} calc_params_t;

void Commander_Init(void);
void Commander_ProcessByte(uint8_t c);
uint8_t Commander_HasNew(void);
uint8_t Commander_HasMenuRequest(void);
void Commander_GetParams(calc_params_t *out);
void Commander_ClearFlag(void);
void Commander_ClearMenuFlag(void);

#endif // COMMANDER_H
