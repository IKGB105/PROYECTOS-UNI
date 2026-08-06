#ifndef COMMANDER_H
#define COMMANDER_H

#include <stdint.h>

typedef enum { METHOD_XOR = 0 } calc_method_t;

typedef struct {
    calc_method_t method;
    float lr; // learning rate for XOR
    uint16_t epochs; // epochs for XOR
    uint16_t plot_every; // progress stride for XOR plotting
    uint8_t new_data;
} calc_params_t;

void Commander_Init(void);
void Commander_ProcessByte(uint8_t c);
uint8_t Commander_HasNew(void);
void Commander_GetParams(calc_params_t *out);
void Commander_ClearFlag(void);

#endif // COMMANDER_H
