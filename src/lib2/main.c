#include <math.h>
#include "../shared.h"

float Derivative(float A, float deltaX) {
    return (cosf(A + deltaX) - cosf(A - deltaX)) / (2.0f * deltaX);
}

float Pi(int K) {
    float p = 1.0f;
    for (int i = 1; i <= K; ++i) {
        float n = 2.0f * i;
        p *= (n * n) / ((n - 1.0f) * (n + 1.0f));
    }
    return 2.0f * p;
}
