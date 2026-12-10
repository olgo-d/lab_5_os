#include "contract.h"

#include <math.h>

float SinIntegral(float A, float B, float e) {
    if (e <= 0.0f || A > B) {
        return NAN;
    }

    float result = 0.0f;
    float x = A;

    while (x < B) {
        float width = e;
        if (x + width > B) {
            width = B - x;
        }
        result += sinf(x) * width;
        x += width;
    }

    return result;
}

int GCF(int A, int B) {
    if (A <= 0 || B <= 0) {
        return -1;
    }

    while (B != 0) {
        int remainder = A % B;
        A = B;
        B = remainder;
    }

    return A;
}
