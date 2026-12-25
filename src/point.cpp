#include "point.hpp"
#include <cmath>

bool Point::operator==(const Point& another) const {
    return std::abs(x - another.x) <= 1e-6 &&
           std::abs(y - another.y) <= 1e-6;
}

bool Point::operator!=(const Point& another) const {
    return !(*this == another);
}

double Distance(const Point& first, const Point& second) {
    return std::hypot(first.x - second.x, first.y - second.y);
}
