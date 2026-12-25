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

struct Vec4 {
    float x, y, z, w;
};

struct Mat4 {
    float m[4][4];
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

inline Vec4 operator*(const Mat4& a, Vec4 v) {
    const float x[4] = {v.x, v.y, v.z, v.w};
    float r[4] = {};

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            r[i] += a.m[i][j] * x[j];

    return {r[0], r[1], r[2], r[3]};
}

inline Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 result{};

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k)
                result.m[i][j] += a.m[i][k] * b.m[k][j];

    return result;
}

inline Mat4 identity() {
    return Mat4{{
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1},
    }};
}

inline Mat4 translation(float x, float y, float z) {
    return Mat4{{
        {1, 0, 0, x},
        {0, 1, 0, y},
        {0, 0, 1, z},
        {0, 0, 0, 1},
    }};
}

inline Mat4 rotation_y(float theta) {
    float c = std::cos(theta);
    float s = std::sin(theta);

    return Mat4{{
        {c, 0, s, 0},
        {0, 1, 0, 0},
        {-s, 0, c, 0},
        {0, 0, 0, 1},
    }};
}

inline Mat4 rotation_x(float theta) {
    float c = std::cos(theta);
    float s = std::sin(theta);

    return Mat4{{
        {1, 0, 0, 0},
        {0, c, -s, 0},
        {0, s, c, 0},
        {0, 0, 0, 1},
    }};
}

inline Mat4 view_matrix(Vec3 position, float yaw, float pitch) {
    return rotation_x(-pitch) * rotation_y(-yaw) *
           translation(-position.x, -position.y, -position.z);
}

inline Mat4 perspective(float fov_y, float aspect, float near) {
    float f = 1.0f / std::tan(fov_y * 0.5f);

    return Mat4{{
        {f / aspect, 0, 0, 0},
        {0, f, 0, 0},
        {0, 0, 1, -near},
        {0, 0, 1, 0},
    }};
}

inline Vec3 perspective_divide(Vec4 p) {
    return Vec3{
        p.x / p.w,
        p.y / p.w,
        p.z / p.w,
    };
}

}  // namespace gfx
