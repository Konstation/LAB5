#include <math.h>
#include "../shared.h"

float Derivative(float A, float deltaX) {
    return (cosf(A + deltaX) - cosf(A)) / deltaX;
}

float Pi(int K) {
    float sum = 0.0f;
    for (int i = 0; i < K; ++i) {
        float term = 1.0f / (2.0f * i + 1.0f);
        sum += (i % 2 == 0) ? term : -term;
    }
    return 4.0f * sum;
}
