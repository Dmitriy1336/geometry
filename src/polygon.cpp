#include "polygon.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>

using geometry_detail::Vector;
using geometry_detail::AlmostEqual;

Polygon::Polygon(const std::vector<Point>& points) : vertices_(points) {}
Polygon::Polygon(std::initializer_list<Point> points) : vertices_(points) {}
std::size_t Polygon::VerticesCount() const { return vertices_.size(); }
const std::vector<Point>& Polygon::GetVertices() const { return vertices_; }

bool Polygon::IsConvex() const {
    int sign = 0;
    const auto n = VerticesCount();
    for (std::size_t i = 0; i < n; ++i) {
        Vector a(vertices_[i], vertices_[(i + 1) % n]);
        Vector b(vertices_[(i + 1) % n], vertices_[(i + 2) % n]);
        long double cross = static_cast<long double>(a.x) * b.y - static_cast<long double>(a.y) * b.x;
        if (cross == 0) continue;
        int current = cross > 0 ? 1 : -1;
        if (sign != 0 && current != sign) return false;
        sign = current;
    }
    return true;
}
double Polygon::Perimeter() const {
    double sum = 0;
    for (std::size_t i = 0; i < VerticesCount(); ++i)
        sum += Distance(vertices_[i], vertices_[(i + 1) % VerticesCount()]);
    return sum;
}
double Polygon::Area() const {
    if (VerticesCount() < 3) return 0;
    long double sum = 0;
    for (std::size_t i = 1; i + 1 < VerticesCount(); ++i) {
        Vector a(vertices_[0], vertices_[i]);
        Vector b(vertices_[0], vertices_[i + 1]);
        sum += static_cast<long double>(a.x) * b.y - static_cast<long double>(a.y) * b.x;
    }
    return static_cast<double>(std::abs(sum) / 2);
}

bool Polygon::Match(const Polygon& another, bool exact, bool congruent) const {
    const std::size_t n = VerticesCount();
    if (n != another.VerticesCount()) return false;
    if (n == 0) return true;
    const auto& v = another.vertices_;
    for (std::size_t start = 0; start < n; ++start) {
        for (int direction : {1, -1}) {
            auto index = [&](std::size_t i) {
                return direction == 1 ? (start + i) % n : (start + n - i) % n;
            };
            if (exact) {
                bool equal = true;
                for (std::size_t i = 0; i < n && equal; ++i)
                    equal = vertices_[i] == v[index(i)];
                if (equal) return true;
                continue;
            }
            if (n == 1) return true;
            Vector a(vertices_[0], vertices_[1]);
            Vector b(v[start], v[index(1)]);
            double la = a.Length(), lb = b.Length();
            if (la == 0 || lb == 0) {
                if (la != lb) continue;
                bool all_same = true;
                for (std::size_t i = 1; i < n; ++i)
                    all_same &= vertices_[i] == vertices_[0] && v[index(i)] == v[start];
                if (all_same) return true;
                continue;
            }
            if (congruent && !AlmostEqual(la, lb)) continue;
            Vector unit_a = a * (1 / la), unit_b = b * (1 / lb);
            for (int reflection : {1, -1}) {
                bool same = true;
                for (std::size_t i = 2; i < n && same; ++i) {
                    Vector p = Vector(vertices_[0], vertices_[i]) * (1 / la);
                    Vector q = Vector(v[start], v[index(i)]) * (1 / lb);
                    same = AlmostEqual(unit_a.Dot(p), unit_b.Dot(q)) && AlmostEqual(unit_a.Cross(p), reflection * unit_b.Cross(q));
                }
                if (same) return true;
            }
        }
    }
    return false;
}
bool Polygon::operator==(const Shape& another) const {
    auto polygon = dynamic_cast<const Polygon*>(&another);
    return polygon && Match(*polygon, true, false);
}
bool Polygon::IsCongruentTo(const Shape& another) const {
    auto polygon = dynamic_cast<const Polygon*>(&another);
    return polygon && Match(*polygon, false, true);
}
bool Polygon::IsSimilarTo(const Shape& another) const {
    auto polygon = dynamic_cast<const Polygon*>(&another);
    return polygon && Match(*polygon, false, false);
}
bool Polygon::ContainsPoint(const Point& point) const {
    bool inside = false;
    for (std::size_t i = 0; i < VerticesCount(); ++i) {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % VerticesCount()];
        Vector edge(a, b), ap(a, point), bp(b, point);
        long double cross = static_cast<long double>(edge.x) * ap.y - static_cast<long double>(edge.y) * ap.x;
        double length = edge.Length();
        if (length == 0) {
            if (point == a) return true;
            continue;
        }
        if (std::abs(cross) <= 1e-7 * length && ap.Dot(bp) <= 1e-7 * length) return true;
        if ((a.y > point.y) != (b.y > point.y) && ((cross > 0) == (b.y > a.y))) inside = !inside;
    }
    return inside;
}
void Polygon::Rotate(const Point& center, double angle) {
    for (Point& p : vertices_) p = geometry_detail::Rotated(p, center, angle);
}
void Polygon::Reflect(const Point& center) { Scale(center, -1); }
void Polygon::Reflect(const Line& axis) {
    for (Point& p : vertices_) p = axis.Reflected(p);
}
void Polygon::Scale(const Point& center, double coefficient) {
    for (Point& p : vertices_) p = geometry_detail::Scaled(p, center, coefficient);
}
