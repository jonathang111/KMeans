#pragma once
#include <math.h>

struct Point {
    double x, y;
    double distanceTo(const Point& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
    }
};