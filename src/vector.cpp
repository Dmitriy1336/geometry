#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace geometry_detail {
Vector::Vector(double x, double y) : x(x), y(y) {}
Vector::Vector(const Point& from, const Point& to)
    : x(to.x - from.x), y(to.y - from.y) {}
double Vector::Length() const {
    return std::hypot(x, y);
}
double Vector::Dot(const Vector& another) const {
    return x * another.x + y * another.y;
}
double Vector::Cross(const Vector& another) const {
    return x * another.y - y * another.x;
}
Vector Vector::operator*(double coefficient) const {
    return {x * coefficient, y * coefficient};
}
Vector Vector::operator+(const Vector& another) const {
    return {x + another.x, y + another.y};
}
Vector Vector::Perpendicular() const { return {-y, x}; }

Point Translate(const Point& point, const Vector& vector) {
    return {point.x + vector.x, point.y + vector.y};
}
Point Midpoint(const Point& a, const Point& b) {
    return {a.x / 2 + b.x / 2, a.y / 2 + b.y / 2};
}
Point Rotated(const Point& point, const Point& center, double angle) {
    double radians = std::remainder(angle, 360.0) * std::numbers::pi / 180;
    double c = std::cos(radians), s = std::sin(radians);
    Vector v(center, point);
    return Translate(center, {v.x * c - v.y * s, v.x * s + v.y * c});
}
Point Scaled(const Point& point, const Point& center, double coefficient) {
    return Translate(center, Vector(center, point) * coefficient);
}
bool AlmostEqual(double a, double b) {
    return std::abs(a - b) <= 1e-6 * std::max({1.0, std::abs(a), std::abs(b)});
}

double EllipticIntegral(double k) {
    k = std::clamp(std::abs(k), 0.0, 1.0);
    if (k == 1) return 1;
    double a = 1, b = std::sqrt((1 - k) * (1 + k));
    double sum = k * k / 2;
    double factor = 1;
    while (std::abs(a - b) > 1e-15 * a) {
        double c = (a - b) / 2;
        sum += factor * c * c;
        factor *= 2;
        double next = (a + b) / 2;
        b = std::sqrt(a * b);
        a = next;
    }
    return std::numbers::pi / (2 * a) * (1 - sum);
}
}
