#include "ellipse.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

using geometry_detail::Vector;
using geometry_detail::AlmostEqual;
Ellipse::Ellipse(const Point& first, const Point& second, double distance_sum)
    : first_(first), second_(second), a_(std::abs(distance_sum) / 2) {}
std::pair<Point, Point> Ellipse::Focuses() const { return {first_, second_}; }
Point Ellipse::Center() const {
    return geometry_detail::Midpoint(first_, second_);
}
double Ellipse::SemiMajor() const {
    return a_;
}
double Ellipse::FocalRadius() const {
    return Distance(first_, second_) / 2;
}
double Ellipse::SemiMinor() const {
    double c = FocalRadius();
    return std::sqrt(std::max(0.0, (a_ - c) * (a_ + c)));
}
double Ellipse::Eccentricity() const {
    return a_ == 0 ? 0 : FocalRadius() / a_;
}
std::pair<Line, Line> Ellipse::Directrices() const {
    double e = Eccentricity();
    if (e == 0) throw std::domain_error("Circle has no finite directrices");
    Vector unit(first_, second_);
    unit = unit * (1 / unit.Length());
    Point left = geometry_detail::Translate(Center(), unit * (-a_ / e));
    Point right = geometry_detail::Translate(Center(), unit * (a_ / e));
    return {Line(left, geometry_detail::Translate(left, unit.Perpendicular())),
            Line(right, geometry_detail::Translate(right, unit.Perpendicular()))};
}
double Ellipse::Perimeter() const {
    return 4 * a_ * geometry_detail::EllipticIntegral(Eccentricity());
}
double Ellipse::Area() const {
    return std::numbers::pi * a_ * SemiMinor();
}
bool Ellipse::operator==(const Shape& another) const {
    auto e = dynamic_cast<const Ellipse*>(&another);
    return e && std::abs(a_ - e->a_) <= 1e-6 &&
           ((first_ == e->first_ && second_ == e->second_) ||
            (first_ == e->second_ && second_ == e->first_));
}
bool Ellipse::IsCongruentTo(const Shape& another) const {
    auto e = dynamic_cast<const Ellipse*>(&another);
    return e && AlmostEqual(a_, e->a_) && AlmostEqual(FocalRadius(), e->FocalRadius());
}
bool Ellipse::IsSimilarTo(const Shape& another) const {
    auto e = dynamic_cast<const Ellipse*>(&another);
    return e && (a_ == 0) == (e->a_ == 0) &&
           AlmostEqual(Eccentricity(), e->Eccentricity());
}
bool Ellipse::ContainsPoint(const Point& point) const {
    return Distance(point, first_) + Distance(point, second_) <= 2 * a_ + 1e-7;
}
void Ellipse::Rotate(const Point& center, double angle) {
    first_ = geometry_detail::Rotated(first_, center, angle);
    second_ = geometry_detail::Rotated(second_, center, angle);
}
void Ellipse::Reflect(const Point& center) { Scale(center, -1); }
void Ellipse::Reflect(const Line& axis) {
    first_ = axis.Reflected(first_);
    second_ = axis.Reflected(second_);
}
void Ellipse::Scale(const Point& center, double coefficient) {
    first_ = geometry_detail::Scaled(first_, center, coefficient);
    second_ = geometry_detail::Scaled(second_, center, coefficient);
    a_ *= std::abs(coefficient);
}
