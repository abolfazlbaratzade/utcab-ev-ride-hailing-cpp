#ifndef UTCAB_POINT_H
#define UTCAB_POINT_H

#include <cstdlib>

class Point {
public:
    Point(int x = 0, int y = 0) : x_(x), y_(y) {}
    int x() const { return x_; }
    int y() const { return y_; }
    int distanceTo(const Point& other) const {
        return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
    }
private:
    int x_;
    int y_;
};

#endif