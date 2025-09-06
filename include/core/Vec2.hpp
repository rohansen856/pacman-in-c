#pragma once
#include <cmath>

struct Vec2 {
    int x, y;

    Vec2() : x(0), y(0) {}
    Vec2(int x, int y) : x(x), y(y) {}

    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }

    Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }

    bool operator==(const Vec2& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Vec2& other) const {
        return !(*this == other);
    }

    bool operator<(const Vec2& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    int manhattanDistance(const Vec2& other) const {
        return abs(x - other.x) + abs(y - other.y);
    }
};