#pragma once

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

}  // namespace gfx
