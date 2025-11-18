#pragma once
#include <array>
#include <cmath>

// 类型别名方便使用
using Vec3f = std::array<float, 3>;

// ----------- 向量加法 -----------
Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    return { a[0] + b[0], a[1] + b[1], a[2] + b[2] };
}

// ----------- 向量减法 -----------
Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    return { a[0] - b[0], a[1] - b[1], a[2] - b[2] };
}

// ----------- 标量乘法 -----------
Vec3f operator*(const Vec3f& v, int s) {
    return { v[0] * s, v[1] * s, v[2] * s };
}

Vec3f operator*(int s, const Vec3f& v) {
    return v * s; // 使用上面的
}

// ----------- 标量除法 -----------
Vec3f operator/(const Vec3f& v, int s) {
    return { v[0] / s, v[1] / s, v[2] / s };
}

// ----------- 自身加减乘除 -----------
Vec3f& operator+=(Vec3f& a, const Vec3f& b) {
    a[0] += b[0]; a[1] += b[1]; a[2] += b[2];
    return a;
}

Vec3f& operator-=(Vec3f a, const Vec3f b) {
    a[0] -= b[0]; a[1] -= b[1]; a[2] -= b[2];
    return a;
}

Vec3f& operator*=(Vec3f& v, int s) {
    v[0] *= s; v[1] *= s; v[2] *= s;
    return v;
}

Vec3f& operator/=(Vec3f& v, int s) {
    v[0] /= s; v[1] /= s; v[2] /= s;
    return v;
}

// ----------- 点积（内积）-----------
float dot(const Vec3f& a, const Vec3f& b) {
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

// ----------- 叉积 -----------
Vec3f cross(const Vec3f& a, const Vec3f& b) {
    return {
        a[1]*b[2] - a[2]*b[1],
        a[2]*b[0] - a[0]*b[2],
        a[0]*b[1] - a[1]*b[0]
    };
}

inline void normalize(Vec3f& a) {
    float length = std::sqrt(a[0]*a[0] + a[1]*a[1] + a[2]*a[2]);
    if (length > 1e-8) {  // 避免除以零
        a[0] /= length;
        a[1] /= length;
        a[2] /= length;
    }
}
