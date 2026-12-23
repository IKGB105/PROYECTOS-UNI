#include "commander.h"
#include <string.h>
#include <stdlib.h>

static char line_buf[128];
static uint16_t line_idx = 0;
static calc_params_t params = {METHOD_SIMPSON, 1.0f, 0.0f, 0};

// Helper: lowercase compare
static int str_icmp(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a; if (ca >= 'A' && ca <= 'Z') ca += 'a' - 'A';
        char cb = *b; if (cb >= 'A' && cb <= 'Z') cb += 'a' - 'A';
        if (ca != cb) return (int)ca - (int)cb;
        a++; b++;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

void Commander_Init(void) {
    line_idx = 0;
    memset(line_buf, 0, sizeof(line_buf));
    params.method = METHOD_SIMPSON;
    params.amplitude = 1.0f;
    params.y0 = 0.0f;
    params.new_data = 0;
}

static void parse_line(char *ln) {
    char *p = ln;

    while (*p == ' ' || *p == '\t') p++;
    if (*p == '\0') return;

    if (str_icmp(p, "HELLO") == 0) {
        params.new_data = 0;
        return;
    }

    if (str_icmp(p, "CALC_VRMS") == 0) {
        params.method = METHOD_SIMPSON;
        params.new_data = 1;
        return;
    }

    if (str_icmp(p, "CALC_RK2") == 0) {
        params.method = METHOD_RALSTON;
        params.new_data = 1;
        return;
    }

    // KEY=VALUE updates (one per line in ESP protocol)
    char *eq = strchr(p, '=');
    if (!eq) {
        return;
    }

    *eq = '\0';
    char *key = p;
    char *val = eq + 1;

    while (*val == ' ' || *val == '\t') val++;

    // Trim trailing spaces
    char *end = val + strlen(val);
    while (end > val && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' || end[-1] == '\n')) {
        end--;
    }
    *end = '\0';

    if (str_icmp(key, "METHOD") == 0) {
        if (str_icmp(val, "SIMPSON") == 0) {
            params.method = METHOD_SIMPSON;
        } else if (str_icmp(val, "RALSTON") == 0) {
            params.method = METHOD_RALSTON;
        }
    } else if (str_icmp(key, "A") == 0 || str_icmp(key, "AMPLITUDE") == 0) {
        params.amplitude = atof(val);
    } else if (str_icmp(key, "Y0") == 0) {
        params.y0 = atof(val);
    }

    // Solo actualizar parámetros; el cálculo se dispara con CALC_VRMS/CALC_RK2.
}

void Commander_ProcessByte(uint8_t c) {
    if (c == '\r') return; // ignore
    if (c == '\n') {
        line_buf[line_idx] = '\0';
        parse_line(line_buf);
        line_idx = 0;
        line_buf[0] = '\0';
        return;
    }
    if (line_idx < (int)(sizeof(line_buf)-1)) {
        line_buf[line_idx++] = (char)c;
    } else {
        // overflow, reset
        line_idx = 0;
        line_buf[0] = '\0';
    }
}

uint8_t Commander_HasNew(void) {
    return params.new_data;
}

void Commander_GetParams(calc_params_t *out) {
    if (!out) return;
    *out = params;
}

void Commander_ClearFlag(void) {
    params.new_data = 0;
}
