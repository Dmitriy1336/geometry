#include "line.hpp"
#include <cmath>

Line::Line(const Point& first, const Point& second)
    : a_(first.y - second.y), b_(second.x - first.x), c_(0) {
    Normalize();
    c_ = -(a_ * first.x + b_ * first.y);
}
Line::Line(double slope, double intercept) : Line(Point{0, intercept}, slope) {}
Line::Line(const Point& point, double slope)
    : a_(std::isinf(slope) ? 1 : slope), b_(std::isinf(slope) ? 0 : -1), c_(0) {
    Normalize();
    c_ = -(a_ * point.x + b_ * point.y);
}
void Line::Normalize() {
    double length = std::hypot(a_, b_);
    if (length == 0) {
        a_ = 0;
        b_ = 1;
        return;
    }
    a_ /= length;
    b_ /= length;
}
bool Line::operator==(const Line& another) const {
    double sign = a_ * another.a_ + b_ * another.b_ >= 0 ? 1 : -1;
    return std::abs(a_ - sign * another.a_) <= 1e-7 &&
           std::abs(b_ - sign * another.b_) <= 1e-7 &&
           std::abs(c_ - sign * another.c_) <= 1e-6;
}
bool Line::operator!=(const Line& another) const { return !(*this == another); }
double Line::SignedDistance(const Point& point) const {
    return a_ * point.x + b_ * point.y + c_;
}
Point Line::Reflected(const Point& point) const {
    double d = SignedDistance(point);
    return {point.x - 2 * a_ * d, point.y - 2 * b_ * d};
}
double Distance(const Point& point, const Line& line) {
    return std::abs(line.SignedDistance(point));
}
double Distance(const Line& line, const Point& point) {
    return Distance(point, line);
}
