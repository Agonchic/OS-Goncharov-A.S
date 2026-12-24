#include <math.h>

float sin_integral(float a, float b, float e) {
    if (e <= 0.0f) return 0.0f;
    if (a > b) { float t = a; a = b; b = t; }

    float sum = 0.0f;
    float x = a;
    while (x + e < b) {
        sum += (sinf(x) + sinf(x + e)) * e / 2.0f;
        x += e;
    }
    if (x < b) {
        sum += (sinf(x) + sinf(b)) * (b - x) / 2.0f;
    }
    return sum;
}
