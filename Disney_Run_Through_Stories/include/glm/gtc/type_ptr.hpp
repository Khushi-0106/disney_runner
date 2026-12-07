#ifndef GLM_GTC_TYPE_PTR_HPP
#define GLM_GTC_TYPE_PTR_HPP

#include "../glm.hpp"

namespace glm {

inline const float* value_ptr(const mat4& m) {
    return &(m.data[0].x);
}

inline const float* value_ptr(const vec4& v) {
    return &(v.x);
}

inline const float* value_ptr(const vec3& v) {
    return &(v.x);
}

inline const float* value_ptr(const vec2& v) {
    return &(v.x);
}

inline float* value_ptr(mat4& m) {
    return &(m.data[0].x);
}

inline float* value_ptr(vec4& v) {
    return &(v.x);
}

inline float* value_ptr(vec3& v) {
    return &(v.x);
}

inline float* value_ptr(vec2& v) {
    return &(v.x);
}

} // namespace glm

#endif // GLM_GTC_TYPE_PTR_HPP
