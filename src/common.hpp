#pragma once

struct Point { 
    int x = 0;
    int y = 0;
};

inline Point operator+(const Point& lhs, const Point& rhs) {
    return { lhs.x + rhs.x, lhs.y + rhs.y };
}

inline Point operator-(const Point& lhs, const Point& rhs) {
    return { lhs.x - rhs.x, lhs.y - rhs.y };
}
