#include "math_constants.h"
#include "operations.h"

#include <cmath>

namespace {
enum CalcMode { RAD, DEG, GRA };
CalcMode current_mode = DEG;
}

float Division(float operator1, float operator2) { return operator1 / operator2; }
float Multiplication(float operator1, float operator2) { return operator1 * operator2; }
float Sum(float operator1, float operator2) { return operator1 + operator2; }
float Difference(float operator1, float operator2) { return operator1 - operator2; }

float PowerInteger(float number, int exponent) {
    return powf(number, static_cast<float>(exponent));
}

float Power(float number, float exponent) {
    return powf(number, exponent);
}

float Factorial(int number) {
    if (number < 0) return NAN;
    float result = 1.0f;
    for (int factor = 2; factor <= number; ++factor) {
        result *= static_cast<float>(factor);
        if (!std::isfinite(result)) return result;
    }
    return result;
}

float SquareRoot(float number) {
    if (number < 0.0f) return NAN;
    return sqrtf(number);
}

float Root(float number, float degree) {
    if (degree == 0.0f || (number == 0.0f && degree < 0.0f)) return NAN;

    if (number < 0.0f) {
        const float roundedDegree = roundf(degree);
        if (fabsf(degree - roundedDegree) > 0.00001f ||
            fmodf(fabsf(roundedDegree), 2.0f) == 0.0f) {
            return NAN;
        }
        return -powf(-number, 1.0f / degree);
    }

    return powf(number, 1.0f / degree);
}

float ConvertToRadians(float angle) {
    if (current_mode == DEG) return angle * (Pi() / 180.0f);
    if (current_mode == GRA) return angle * (Pi() / 200.0f);
    return angle;
}

float Sin(float angle) {
    return sinf(ConvertToRadians(angle));
}

float Cos(float angle) {
    return cosf(ConvertToRadians(angle));
}

float Tg(float angle) {
    const float radians = ConvertToRadians(angle);
    const float cosine = cosf(radians);
    if (fabsf(cosine) < 0.000001f) return NAN;
    return sinf(radians) / cosine;
}

float Ln(float number) {
    if (number <= 0.0f) return NAN;
    return logf(number);
}

float Log(float number, float base) {
    if (number <= 0.0f || base <= 0.0f || base == 1.0f) return NAN;
    return logf(number) / logf(base);
}
