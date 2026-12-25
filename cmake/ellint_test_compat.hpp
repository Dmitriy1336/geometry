#pragma once
#include <cmath>
#include <numbers>

// Test-only substitute on standard libraries missing the C++17 function.
// Composite Simpson integration is independent of the geometry implementation.
namespace std {
inline double comp_ellint_2(double k) {
    constexpr int n = 4096;
    const double h = std::numbers::pi / (2 * n);
    double sum = 0;
    for (int i = 0; i <= n; ++i) {
        double s = std::sin(i * h);
        double value = std::sqrt(1 - k * k * s * s);
        sum += value * (i == 0 || i == n ? 1 : (i % 2 == 0 ? 2 : 4));
    }
    return sum * h / 3;
}
}
