#pragma once
#include "point.hpp"

class Line {
public:
    Line(const Point& first, const Point& second);
    Line(double slope, double intercept);
    Line(const Point& point, double slope);
    bool operator==(const Line& another) const;
    bool operator!=(const Line& another) const;

    double SignedDistance(const Point& point) const;
    Point Reflected(const Point& point) const;
private:
    // ax + by + c = 0, with a*a + b*b = 1.
    double a_, b_, c_;
    void Normalize();
};

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
