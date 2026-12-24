#include <math.h>

float sin_integral(float a, float b, float e) {
    if (e <= 0.0f) return 0.0f;
    if (a > b) { float t = a; a = b; b = t; }

    float sum = 0.0f;
    float x = a;
    while (x < b) {
        sum += sinf(x) * e;
        x += e;
    }
    return sum;
}
