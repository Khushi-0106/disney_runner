#ifndef GLM_GTC_MATRIX_TRANSFORM_HPP
#define GLM_GTC_MATRIX_TRANSFORM_HPP

#include "../glm.hpp"

namespace glm {

inline mat4 translate(const mat4& m, const vec3& v) {
    mat4 res = m;
    res[3] = m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3];
    return res;
}

inline mat4 scale(const mat4& m, const vec3& v) {
    mat4 res;
    res[0] = m[0] * v.x;
    res[1] = m[1] * v.y;
    res[2] = m[2] * v.z;
    res[3] = m[3];
    return res;
}

inline mat4 rotate(const mat4& m, float angle, const vec3& v) {
    float a = angle;
    float c = std::cos(a);
    float s = std::sin(a);

    vec3 axis = normalize(v);
    vec3 temp = axis * (1.0f - c);

    mat4 rot;
    rot[0][0] = c + temp.x * axis.x;
    rot[0][1] = temp.x * axis.y + s * axis.z;
    rot[0][2] = temp.x * axis.z - s * axis.y;
    rot[0][3] = 0.0f;

    rot[1][0] = temp.y * axis.x - s * axis.z;
    rot[1][1] = c + temp.y * axis.y;
    rot[1][2] = temp.y * axis.z + s * axis.x;
    rot[1][3] = 0.0f;

    rot[2][0] = temp.z * axis.x + s * axis.y;
    rot[2][1] = temp.z * axis.y - s * axis.x;
    rot[2][2] = c + temp.z * axis.z;
    rot[2][3] = 0.0f;

    rot[3][0] = 0.0f;
    rot[3][1] = 0.0f;
    rot[3][2] = 0.0f;
    rot[3][3] = 1.0f;

    mat4 res;
    res[0] = m[0] * rot[0][0] + m[1] * rot[0][1] + m[2] * rot[0][2];
    res[1] = m[0] * rot[1][0] + m[1] * rot[1][1] + m[2] * rot[1][2];
    res[2] = m[0] * rot[2][0] + m[1] * rot[2][1] + m[2] * rot[2][2];
    res[3] = m[3];
    return res;
}

inline mat4 perspective(float fovy, float aspect, float zNear, float zFar) {
    float tanHalfFovy = std::tan(fovy / 2.0f);
    mat4 res(0.0f);
    res[0][0] = 1.0f / (aspect * tanHalfFovy);
    res[1][1] = 1.0f / (tanHalfFovy);
    res[2][2] = -(zFar + zNear) / (zFar - zNear);
    res[2][3] = -1.0f;
    res[3][2] = -(2.0f * zFar * zNear) / (zFar - zNear);
    return res;
}

inline mat4 ortho(float left, float right, float bottom, float top, float zNear = -1.0f, float zFar = 1.0f) {
    mat4 res(1.0f);
    res[0][0] = 2.0f / (right - left);
    res[1][1] = 2.0f / (top - bottom);
    res[2][2] = -2.0f / (zFar - zNear);
    res[3][0] = -(right + left) / (right - left);
    res[3][1] = -(top + bottom) / (top - bottom);
    res[3][2] = -(zFar + zNear) / (zFar - zNear);
    return res;
}

inline mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up) {
    vec3 f = normalize(center - eye);
    vec3 s = normalize(cross(f, up));
    vec3 u = cross(s, f);

    mat4 res(1.0f);
    res[0][0] = s.x;
    res[1][0] = s.y;
    res[2][0] = s.z;
    res[0][1] = u.x;
    res[1][1] = u.y;
    res[2][1] = u.z;
    res[0][2] = -f.x;
    res[1][2] = -f.y;
    res[2][2] = -f.z;
    res[3][0] = -dot(s, eye);
    res[3][1] = -dot(u, eye);
    res[3][2] =  dot(f, eye);
    return res;
}

} // namespace glm

#endif // GLM_GTC_MATRIX_TRANSFORM_HPP
