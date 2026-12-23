#include "commander.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static char line_buf[128];
static uint16_t line_idx = 0;
static calc_params_t params = {METHOD_SIMPSON, VIEW_RESULT, 1.0f, 0.0f, 0.1f, 50.0f, 20U, 0.005f, 0.0f, 100.0f, 1.0f, {{0}}, 0, 0, 0};

static void load_default_gauss_matrix(void) {
    const double default_matrix[GJ_N][GJ_N + 1] = {
        {10.0, -1.0,  2.0,  0.0,  0.0,  0.0, 14.0},
        {-1.0, 11.0, -1.0,  3.0,  0.0,  0.0, 30.0},
        { 2.0, -1.0, 10.0, -1.0,  0.0,  0.0, 26.0},
        { 0.0,  3.0, -1.0,  8.0, -2.0,  0.0, 25.0},
        { 0.0,  0.0,  0.0, -2.0,  6.0, -1.0, 16.0},
        { 0.0,  0.0,  0.0,  0.0, -1.0,  5.0, 25.0}
    };

    for (int i = 0; i < GJ_N; i++) {
        for (int j = 0; j < GJ_N + 1; j++) {
            params.gauss_matrix[i][j] = default_matrix[i][j];
        }
    }
    params.gauss_matrix_custom = 0;
}

static int parse_gauss_row(const char *key, const char *val) {
    if (strncmp(key, "GJROW", 5) != 0) {
        return 0;
    }

    int row = atoi(key + 5);
    if (row < 0 || row >= GJ_N) {
        return 0;
    }

    double values[GJ_N + 1] = {0};
    char buffer[128];
    strncpy(buffer, val, sizeof(buffer) - 1U);
    buffer[sizeof(buffer) - 1U] = '\0';

    char *token = strtok(buffer, ",");
    int col = 0;
    while (token && col < GJ_N + 1) {
        values[col++] = atof(token);
        token = strtok(NULL, ",");
    }

    if (col != GJ_N + 1) {
        return 0;
    }

    for (int i = 0; i < GJ_N + 1; i++) {
        params.gauss_matrix[row][i] = values[i];
    }
    params.gauss_matrix_custom = 1;
    return 1;
}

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
    params.view = VIEW_RESULT;
    params.amplitude = 1.0f;
    params.y0 = 0.0f;
    params.ralston_h = 0.1f;
    params.ralston_tf = 50.0f;
    params.newton_points = 20U;
    params.newton_t_query = 0.005f;
    params.bisection_a = 0.0f;
    params.bisection_b = 100.0f;
    params.gauss_rhs_scale = 1.0f;
    load_default_gauss_matrix();
    params.menu_request = 1;
    params.new_data = 0;
}

static void parse_line(char *ln) {
    char *p = ln;

    while (*p == ' ' || *p == '\t') p++;
    if (*p == '\0') return;

    if (str_icmp(p, "HELLO") == 0) {
        params.menu_request = 1;
        return;
    }

    if (str_icmp(p, "MENU") == 0) {
        params.menu_request = 1;
        params.new_data = 0;
        return;
    }

    if (str_icmp(p, "RESULT") == 0 || str_icmp(p, "VIEW=RESULT") == 0) {
        params.view = VIEW_RESULT;
        return;
    }

    if (str_icmp(p, "GRAPH") == 0 || str_icmp(p, "VIEW=GRAPH") == 0) {
        params.view = VIEW_GRAPH;
        return;
    }

    if (str_icmp(p, "CALC_VRMS") == 0) {
        params.method = METHOD_SIMPSON;
        params.new_data = 1;
        params.menu_request = 0;
        return;
    }

    if (str_icmp(p, "CALC_RK2") == 0) {
        params.method = METHOD_RALSTON;
        params.new_data = 1;
        params.menu_request = 0;
        return;
    }

    if (str_icmp(p, "CALC_NEWTON") == 0) {
        params.method = METHOD_NEWTON;
        params.new_data = 1;
        params.menu_request = 0;
        return;
    }

    if (str_icmp(p, "CALC_BISECTION") == 0) {
        params.method = METHOD_BISECTION;
        params.new_data = 1;
        params.menu_request = 0;
        return;
    }

    if (str_icmp(p, "CALC_GJ") == 0 || str_icmp(p, "CALC_GAUSSJORDAN") == 0) {
        params.method = METHOD_GAUSSJORDAN;
        params.new_data = 1;
        params.menu_request = 0;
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
        } else if (str_icmp(val, "NEWTON") == 0) {
            params.method = METHOD_NEWTON;
        } else if (str_icmp(val, "BISECTION") == 0) {
            params.method = METHOD_BISECTION;
        } else if (str_icmp(val, "GAUSSJORDAN") == 0 || str_icmp(val, "GJ") == 0) {
            params.method = METHOD_GAUSSJORDAN;
        }
    } else if (str_icmp(key, "VIEW") == 0) {
        if (str_icmp(val, "GRAPH") == 0) {
            params.view = VIEW_GRAPH;
        } else if (str_icmp(val, "RESULT") == 0) {
            params.view = VIEW_RESULT;
        }
    } else if (str_icmp(key, "A") == 0 || str_icmp(key, "AMPLITUDE") == 0) {
        params.amplitude = atof(val);
    } else if (str_icmp(key, "Y0") == 0) {
        params.y0 = atof(val);
    } else if (str_icmp(key, "H") == 0) {
        params.ralston_h = atof(val);
    } else if (str_icmp(key, "TF") == 0) {
        params.ralston_tf = atof(val);
    } else if (str_icmp(key, "NPTS") == 0) {
        int npts = atoi(val);
        if (npts > 0) {
            params.newton_points = (uint16_t)npts;
        }
    } else if (str_icmp(key, "TQ") == 0) {
        params.newton_t_query = atof(val);
    } else if (str_icmp(key, "RA") == 0) {
        params.bisection_a = atof(val);
    } else if (str_icmp(key, "RB") == 0) {
        params.bisection_b = atof(val);
    } else if (str_icmp(key, "GJS") == 0) {
        params.gauss_rhs_scale = atof(val);
    } else if (parse_gauss_row(key, val)) {
        /* matrix row already stored */
    }

    // Solo actualizar parámetros; el cálculo se dispara con CALC_*.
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

uint8_t Commander_HasMenuRequest(void) {
    return params.menu_request;
}

void Commander_GetParams(calc_params_t *out) {
    if (!out) return;
    *out = params;
}

void Commander_ClearFlag(void) {
    params.new_data = 0;
}

void Commander_ClearMenuFlag(void) {
    params.menu_request = 0;
}
