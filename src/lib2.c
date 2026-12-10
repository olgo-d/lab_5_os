#include "contract.h"

#include <math.h>

float SinIntegral(float A, float B, float e) {
    if (e <= 0.0f || A > B) {
        return NAN;
    }

    float result = 0.0f;
    float x = A;

    while (x < B) {
        float next = x + e;
        if (next > B) {
            next = B;
        }

        result += (sinf(x) + sinf(next)) * (next - x) / 2.0f;
        x = next;
    }

    return result;
}

int GCF(int A, int B) {
    if (A <= 0 || B <= 0) {
        return -1;
    }

    int divisor = A < B ? A : B;

    while (divisor > 1) {
        if (A % divisor == 0 && B % divisor == 0) {
            return divisor;
        }
        --divisor;
    }

    return 1;
}
