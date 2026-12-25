#pragma once
#include "point.hpp"

namespace geometry_detail {
struct Vector {
    double x, y;
    Vector(double x, double y);
    Vector(const Point& from, const Point& to);
    double Length() const;
    double Dot(const Vector& another) const;
    double Cross(const Vector& another) const;
    Vector operator*(double coefficient) const;
    Vector operator+(const Vector& another) const;
    Vector Perpendicular() const;
};

Point Translate(const Point& point, const Vector& vector);
Point Midpoint(const Point& a, const Point& b);
Point Rotated(const Point& point, const Point& center, double angle);
Point Scaled(const Point& point, const Point& center, double coefficient);
bool AlmostEqual(double a, double b);
double EllipticIntegral(double k);
}
