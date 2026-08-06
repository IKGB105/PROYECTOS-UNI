#include "newton_interpolation.h"

#include <math.h>
#include <stdlib.h>

static const float t_puntos[] = {
    0.000050000f, 0.000053613f, 0.000057488f, 0.000061642f, 0.000066097f,
    0.000070874f, 0.000075996f, 0.000081488f, 0.000087376f, 0.000093691f,
    0.000100462f, 0.000107722f, 0.000115506f, 0.000123854f, 0.000132804f,
    0.000142402f, 0.000152693f, 0.000163727f, 0.000175560f, 0.000188247f,
    0.000201851f, 0.000216438f, 0.000232079f, 0.000248851f, 0.000266835f,
    0.000286118f, 0.000306795f, 0.000328967f, 0.000352740f, 0.000378232f,
    0.000405565f, 0.000434875f, 0.000466302f, 0.000500000f, 0.000536134f,
    0.000574878f, 0.000616423f, 0.000660971f, 0.000708737f, 0.000759956f,
    0.000814875f, 0.000873764f, 0.000936909f, 0.001004617f, 0.001077217f,
    0.001155065f, 0.001238538f, 0.001328044f, 0.001424018f, 0.001526928f,
    0.001637275f, 0.001755596f, 0.001882468f, 0.002018509f, 0.002164381f,
    0.002320794f, 0.002488512f, 0.002668350f, 0.002861184f, 0.003067954f,
    0.003289666f, 0.003527401f, 0.003782317f, 0.004055654f, 0.004348745f,
    0.004663017f, 0.005000000f, 0.005361336f, 0.005748785f, 0.006164234f,
    0.006609706f, 0.007087371f, 0.007599555f, 0.008148754f, 0.008737642f,
    0.009369087f, 0.010046165f, 0.010772173f, 0.011550649f, 0.012385382f,
    0.013280439f, 0.014240179f, 0.015269278f, 0.016372746f, 0.017555959f,
    0.018824679f, 0.020185086f, 0.021643806f, 0.023207944f, 0.024885118f,
    0.026683496f, 0.028611838f, 0.030679536f, 0.032896661f, 0.035274012f,
    0.037823166f, 0.040556542f, 0.043487450f, 0.046630167f, 0.050000000f
};

static const float v_puntos[] = {
    0.006124553f, 0.007031379f, 0.008071605f, 0.009264651f, 0.010632717f,
    0.012201171f, 0.013998983f, 0.016059225f, 0.018419625f, 0.021123201f,
    0.024218969f, 0.027762736f, 0.031818000f, 0.036456943f, 0.041761546f,
    0.047824824f, 0.054752205f, 0.062663037f, 0.071692256f, 0.081992207f,
    0.093734626f, 0.107112774f, 0.122343737f, 0.139670857f, 0.159366286f,
    0.181733635f, 0.207110659f, 0.235871927f, 0.268431381f, 0.305244677f,
    0.346811171f, 0.393675349f, 0.446427490f, 0.505703278f, 0.572182019f,
    0.646583076f, 0.729660025f, 0.822192018f, 0.924971719f, 1.038789147f,
    1.164410714f, 1.302552730f, 1.453848681f, 1.618809696f, 1.797777836f,
    1.990872128f, 2.197927819f, 2.418429977f, 2.651443531f, 2.895543032f,
    3.148746888f, 3.408462515f, 3.671450689f, 3.933819206f, 4.191057410f,
    4.438123962f, 4.669599681f, 4.879914826f, 5.063655057f, 5.215941793f,
    5.332870500f, 5.411974769f, 5.452666241f, 5.456583153f, 5.427767918f,
    5.372592736f, 5.299368310f, 5.217610018f, 5.136999845f, 5.066164955f,
    5.011478359f, 4.976145860f, 4.959842534f, 4.959073367f, 4.968252368f,
    4.981259932f, 4.993032783f, 5.000671491f, 5.003695094f, 5.003413781f,
    5.001785038f, 5.000344778f, 4.999701475f, 4.999692197f, 4.999889262f,
    5.000014125f, 5.000029882f, 5.000008272f, 4.999997391f, 4.999998275f,
    5.000000106f, 5.000000188f, 4.999999988f, 4.999999987f, 5.000000002f,
    5.000000000f, 5.000000000f, 5.000000000f, 5.000000000f, 5.000000000f
};

static void calculate_divided_differences(NewtonInterpolator *interp) {
    size_t n = interp->num_points;

    for (size_t i = 0; i < n; i++) {
        interp->divided_diff[i * n] = interp->y_values[i];
    }

    for (size_t j = 1; j < n; j++) {
        for (size_t i = 0; i < n - j; i++) {
            interp->divided_diff[i * n + j] =
                (interp->divided_diff[(i + 1) * n + (j - 1)] - interp->divided_diff[i * n + (j - 1)]) /
                (interp->t_values[i + j] - interp->t_values[i]);
        }
    }
}

void Newton_Init_Subsampled(NewtonInterpolator *interp, size_t sample_num) {
    if (!interp) {
        return;
    }

    const size_t total_num = sizeof(t_puntos) / sizeof(t_puntos[0]);
    if (sample_num < 2U) {
        sample_num = 2U;
    }
    if (sample_num > total_num) {
        sample_num = total_num;
    }

    interp->original_num = total_num;
    interp->t_values = (float *)malloc(sample_num * sizeof(float));
    interp->y_values = (float *)malloc(sample_num * sizeof(float));
    interp->divided_diff = (float *)malloc(sample_num * sample_num * sizeof(float));
    interp->num_points = 0;

    if (!interp->t_values || !interp->y_values || !interp->divided_diff) {
        Newton_Free(interp);
        return;
    }

    size_t step = total_num / sample_num;
    if (step == 0U) {
        step = 1U;
    }

    for (size_t i = 0; i < total_num && interp->num_points < sample_num; i += step) {
        interp->t_values[interp->num_points] = t_puntos[i];
        interp->y_values[interp->num_points] = v_puntos[i];
        interp->num_points++;
    }

    if (interp->num_points < sample_num && interp->t_values[interp->num_points - 1U] != t_puntos[total_num - 1U]) {
        interp->t_values[interp->num_points] = t_puntos[total_num - 1U];
        interp->y_values[interp->num_points] = v_puntos[total_num - 1U];
        interp->num_points++;
    }

    calculate_divided_differences(interp);
}

float Newton_Evaluate(const NewtonInterpolator *interp, float t) {
    if (!interp || !interp->t_values || !interp->y_values || !interp->divided_diff || interp->num_points == 0U) {
        return 0.0f;
    }

    if (t < interp->t_values[0] || t > interp->t_values[interp->num_points - 1U]) {
        return 0.0f;
    }

    size_t n = interp->num_points;
    float result = interp->divided_diff[0];
    float prod = 1.0f;

    for (size_t i = 1; i < n; i++) {
        prod *= (t - interp->t_values[i - 1U]);
        result += interp->divided_diff[i * n + i] * prod;
    }

    return result;
}

void Newton_Free(NewtonInterpolator *interp) {
    if (!interp) {
        return;
    }

    free(interp->t_values);
    free(interp->y_values);
    free(interp->divided_diff);
    interp->t_values = NULL;
    interp->y_values = NULL;
    interp->divided_diff = NULL;
    interp->num_points = 0U;
    interp->original_num = 0U;
}

const char *Newton_GetTransferFunction(void) {
    return "H(s) = V0*wn^2 / (s^2 + 2*zeta*wn*s + wn^2)";
}