#ifndef MATH_H
#define MATH_H

#include <cmath>

struct Vec3 {
    float x, y, z;

    Vec3(float X = 0, float Y = 0, float Z = 0) : x(X), y(Y), z(Z) {}

    Vec3 operator+(const Vec3& v) const { return Vec3(x + v.x, y + v.y, z + v.z); }
    Vec3 operator-(const Vec3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
};

inline Vec3 normalize(const Vec3& v) {
    float len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return Vec3(v.x / len, v.y / len, v.z / len);
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

struct Mat4 {
    float m[16];

    static Mat4 identity() {
        Mat4 r{};
        r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
        return r;
    }

    static Mat4 perspective(float fov, float aspect, float nearPlane, float farPlane) {
        Mat4 r{};
        float tanHalf = tanf(fov / 2.0f);

        r.m[0] = 1.0f / (aspect * tanHalf);
        r.m[5] = 1.0f / tanHalf;
        r.m[10] = -(farPlane + nearPlane) / (farPlane - nearPlane);
        r.m[11] = -1.0f;
        r.m[14] = -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);

        return r;
    }

    static Mat4 translate(const Vec3& v) {
        Mat4 r = identity();
        r.m[12] = v.x;
        r.m[13] = v.y;
        r.m[14] = v.z;
        return r;
    }

    static Mat4 scale(const Vec3& v) {
        Mat4 r = identity();
        r.m[0] = v.x;
        r.m[5] = v.y;
        r.m[10] = v.z;
        return r;
    }

    static Mat4 scale(float s) {
        Mat4 r = identity();
        r.m[0] = r.m[5] = r.m[10] = s;
        return r;
    }

    static Mat4 lookAt(const Vec3& pos, const Vec3& target, const Vec3& up) {
        Vec3 f = normalize(target - pos);
        Vec3 s = normalize(cross(f, up));
        Vec3 u = cross(s, f);

        Mat4 r = identity();
        r.m[0] = s.x; r.m[4] = s.y; r.m[8] = s.z;
        r.m[1] = u.x; r.m[5] = u.y; r.m[9] = u.z;
        r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
        r.m[12] = -(s.x * pos.x + s.y * pos.y + s.z * pos.z);
        r.m[13] = -(u.x * pos.x + u.y * pos.y + u.z * pos.z);
        r.m[14] = (f.x * pos.x + f.y * pos.y + f.z * pos.z);
        return r;
    }

    Mat4 operator*(const Mat4& o) const {
        Mat4 r{};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                for (int k = 0; k < 4; k++)
                    r.m[i + j * 4] += m[i + k * 4] * o.m[k + j * 4];
        return r;
    }
};

#endif
