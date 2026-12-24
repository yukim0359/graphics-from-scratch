#pragma once

#include <cmath>

#include "gfx/config.hpp"

namespace gfx {

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;
};

GFX_HOST_DEVICE inline Vec2 operator+(Vec2 a, Vec2 b) {
    return {a.x + b.x, a.y + b.y};
}

GFX_HOST_DEVICE inline Vec2 operator-(Vec2 a, Vec2 b) {
    return {a.x - b.x, a.y - b.y};
}

GFX_HOST_DEVICE inline float cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}

inline Vec3 rotate_y(Vec3 p, float theta) {
    float c = std::cos(theta);
    float s = std::sin(theta);

    return Vec3{
        c * p.x + s * p.z,
        p.y,
        -s * p.x + c * p.z,
    };
}

inline Vec3 rotate_x(Vec3 p, float theta) {
    float c = std::cos(theta);
    float s = std::sin(theta);

    return Vec3{
        p.x,
        c * p.y - s * p.z,
        s * p.y + c * p.z,
    };
}

}  // namespace gfx
