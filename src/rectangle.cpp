#include "rectangle.hpp"
#include "vector.hpp"
#include <cmath>

using geometry_detail::Vector;
namespace {
std::vector<Point> RectangleVertices(const Point& first, const Point& opposite, double ratio) {
    ratio = std::abs(ratio);
    if (ratio > 1) ratio = 1 / ratio;
    Vector diagonal(first, opposite);

    double denominator = 1 + ratio * ratio;
    Vector short_side = diagonal * (ratio * ratio / denominator) +
    diagonal.Perpendicular() * (ratio / denominator);
    Point second = geometry_detail::Translate(first, short_side);
    Point fourth = geometry_detail::Translate(opposite, short_side * (-1));
    return {first, second, opposite, fourth};
}
}
Rectangle::Rectangle(const Point& first, const Point& opposite, double ratio)
    : Polygon(RectangleVertices(first, opposite, ratio)) {}
Point Rectangle::Center() const {
    return geometry_detail::Midpoint(vertices_[0], vertices_[2]);
}
std::pair<Line, Line> Rectangle::Diagonals() const {
    return {Line(vertices_[0], vertices_[2]), Line(vertices_[1], vertices_[3])};
}
