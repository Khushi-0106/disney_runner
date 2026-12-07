#ifndef GLM_HPP
#define GLM_HPP

#include <cmath>
#include <cstddef>
#include <algorithm>
#include <iostream>

namespace glm {

const float PI = 3.14159265358979323846f;

inline float radians(float degrees) {
    return degrees * (PI / 180.0f);
}

inline float degrees(float rad) {
    return rad * (180.0f / PI);
}

inline float clamp(float val, float minVal, float maxVal) {
    return std::max(minVal, std::min(maxVal, val));
}

inline float mix(float x, float y, float a) {
    return x * (1.0f - a) + y * a;
}

// -------------------------------------------------------------
// vec2
// -------------------------------------------------------------
struct vec2 {
    union { float x; float s; };
    union { float y; float t; };
    vec2() : x(0.0f), y(0.0f) {}
    vec2(float s_) : x(s_), y(s_) {}
    vec2(float _x, float _y) : x(_x), y(_y) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    vec2 operator+(const vec2& o) const { return vec2(x + o.x, y + o.y); }
    vec2 operator-(const vec2& o) const { return vec2(x - o.x, y - o.y); }
    vec2 operator*(float s_) const { return vec2(x * s_, y * s_); }
    vec2 operator/(float s_) const { return vec2(x / s_, y / s_); }
    vec2& operator+=(const vec2& o) { x += o.x; y += o.y; return *this; }
    vec2& operator-=(const vec2& o) { x -= o.x; y -= o.y; return *this; }
    vec2& operator*=(float s_) { x *= s_; y *= s_; return *this; }
};

// -------------------------------------------------------------
// vec3
// -------------------------------------------------------------
struct vec4;

struct vec3 {
    union { float x; float r; float s; };
    union { float y; float g; float t; };
    union { float z; float b; float p; };
    vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    vec3(float s_) : x(s_), y(s_), z(s_) {}
    vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    vec3(const vec2& v, float _z) : x(v.x), y(v.y), z(_z) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    vec3 operator+(const vec3& o) const { return vec3(x + o.x, y + o.y, z + o.z); }
    vec3 operator-(const vec3& o) const { return vec3(x - o.x, y - o.y, z - o.z); }
    vec3 operator-() const { return vec3(-x, -y, -z); }
    vec3 operator*(float s_) const { return vec3(x * s_, y * s_, z * s_); }
    vec3 operator*(const vec3& o) const { return vec3(x * o.x, y * o.y, z * o.z); }
    vec3 operator/(float s_) const { return vec3(x / s_, y / s_, z / s_); }
    vec3& operator+=(const vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    vec3& operator-=(const vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    vec3& operator*=(float s_) { x *= s_; y *= s_; z *= s_; return *this; }
};

inline vec3 operator*(float s, const vec3& v) { return v * s; }

inline float dot(const vec3& a, const vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline vec3 cross(const vec3& a, const vec3& b) {
    return vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline float length(const vec3& v) {
    return std::sqrt(dot(v, v));
}

inline float distance(const vec3& a, const vec3& b) {
    return length(a - b);
}

inline vec3 normalize(const vec3& v) {
    float len = length(v);
    if (len > 1e-6f) return v / len;
    return vec3(0.0f);
}

inline vec3 mix(const vec3& x, const vec3& y, float a) {
    return x * (1.0f - a) + y * a;
}

// -------------------------------------------------------------
// vec4
// -------------------------------------------------------------
struct vec4 {
    union { float x; float r; float s; };
    union { float y; float g; float t; };
    union { float z; float b; float p; };
    union { float w; float a; float q; };
    vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    vec4(float s_) : x(s_), y(s_), z(s_), w(s_) {}
    vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    vec4(const vec3& v, float _w) : x(v.x), y(v.y), z(v.z), w(_w) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    vec4 operator+(const vec4& o) const { return vec4(x + o.x, y + o.y, z + o.z, w + o.w); }
    vec4 operator-(const vec4& o) const { return vec4(x - o.x, y - o.y, z - o.z, w - o.w); }
    vec4 operator*(float s_) const { return vec4(x * s_, y * s_, z * s_, w * s_); }
};

// -------------------------------------------------------------
// mat3
// -------------------------------------------------------------
struct mat3 {
    vec3 data[3]; // Column-major
    mat3() {
        data[0] = vec3(1.0f, 0.0f, 0.0f);
        data[1] = vec3(0.0f, 1.0f, 0.0f);
        data[2] = vec3(0.0f, 0.0f, 1.0f);
    }
    vec3& operator[](int col) { return data[col]; }
    const vec3& operator[](int col) const { return data[col]; }
};

// -------------------------------------------------------------
// mat4 (Column-major)
// -------------------------------------------------------------
struct mat4 {
    vec4 data[4]; // data[col][row]
    mat4() {
        data[0] = vec4(1.0f, 0.0f, 0.0f, 0.0f);
        data[1] = vec4(0.0f, 1.0f, 0.0f, 0.0f);
        data[2] = vec4(0.0f, 0.0f, 1.0f, 0.0f);
        data[3] = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    explicit mat4(float s) {
        data[0] = vec4(s, 0.0f, 0.0f, 0.0f);
        data[1] = vec4(0.0f, s, 0.0f, 0.0f);
        data[2] = vec4(0.0f, 0.0f, s, 0.0f);
        data[3] = vec4(0.0f, 0.0f, 0.0f, s);
    }

    vec4& operator[](int col) { return data[col]; }
    const vec4& operator[](int col) const { return data[col]; }

    mat4 operator*(const mat4& m) const {
        mat4 res(0.0f);
        for (int c = 0; c < 4; ++c) {
            for (int r = 0; r < 4; ++r) {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    sum += data[k][r] * m.data[c][k];
                }
                res.data[c][r] = sum;
            }
        }
        return res;
    }

    vec4 operator*(const vec4& v) const {
        vec4 res(0.0f);
        for (int r = 0; r < 4; ++r) {
            res[r] = data[0][r] * v.x + data[1][r] * v.y + data[2][r] * v.z + data[3][r] * v.w;
        }
        return res;
    }
};

} // namespace glm

#endif // GLM_HPP
