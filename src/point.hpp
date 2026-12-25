#pragma once

struct Point {
    double x = 0;
    double y = 0;

    bool operator==(const Point& another) const;
    bool operator!=(const Point& another) const;
};

double Distance(const Point& first, const Point& second);
