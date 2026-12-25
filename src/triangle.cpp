#include "triangle.hpp"
#include "vector.hpp"

using geometry_detail::Vector;
Triangle::Triangle(const Point& a, const Point& b, const Point& c)
    : Polygon({a, b, c}) {}
Point Triangle::Centroid() const {
    const Point& a = vertices_[0];
    Vector u(a, vertices_[1]), v(a, vertices_[2]);
    return geometry_detail::Translate(a, (u + v) * (1.0 / 3));
}
Circle Triangle::CircumscribedCircle() const {
    const Point& a = vertices_[0];
    Vector u(a, vertices_[1]), v(a, vertices_[2]);
    // Solve O*u = |u|^2/2 and O*v = |v|^2/2 relative to vertex a.
    const double d = 2 * u.Cross(v);
    double uu = u.Dot(u), vv = v.Dot(v);
    if (d == 0) return Circle(a, 0);
    Vector center{(uu * v.y - vv * u.y) / d, (u.x * vv - v.x * uu) / d};
    return Circle(geometry_detail::Translate(a, center), center.Length());
}
Circle Triangle::InscribedCircle() const {
    const Point& a = vertices_[0];
    const Point& b = vertices_[1];
    const Point& c = vertices_[2];
    double ab = Distance(a, b), bc = Distance(b, c), ca = Distance(c, a);
    double perimeter = ab + bc + ca;
    if (perimeter == 0) return Circle(a, 0);
    Vector offset = (Vector(a, b) * ca + Vector(a, c) * ab) * (1 / perimeter);
    return Circle(geometry_detail::Translate(a, offset), 2 * Area() / perimeter);
}
Point Triangle::Orthocenter() const {
    Point g = Centroid(), o = CircumscribedCircle().Center();
    // H = 3G - 2O.
    return geometry_detail::Translate(g, Vector(o, g) * 2);
}
Line Triangle::EulerLine() const {
    Point o = CircumscribedCircle().Center(), g = Centroid();
    if (o == g) return Line(g, 0.0);
    return Line(o, g);
}
Circle Triangle::NinePointsCircle() const {
    Circle circ = CircumscribedCircle();
    return Circle(geometry_detail::Midpoint(circ.Center(), Orthocenter()), circ.Radius() / 2);
}
