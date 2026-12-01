#ifndef Quaternion_hpp
#define Quaternion_hpp

#include "Vector.hpp"
#include <limits>

struct Quat {
    float w{1.0f};
    float x{};
    float y{};
    float z{};
};

namespace Math {

inline constexpr float Dot(const Quat& a, const Quat& b) {
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Quat Normalize(const Quat& q) {
    const float length = std::sqrt(Dot(q, q));
    if (length == 0.0f)
        return {};
    const float scale = 1.0f / length;
    return {q.w * scale, q.x * scale, q.y * scale, q.z * scale};
}

inline Quat QuaternionFromEuler(const Vec3& radians) {
    const Vec3 half = radians * 0.5f;
    const float sx = std::sin(half.x);
    const float sy = std::sin(half.y);
    const float sz = std::sin(half.z);
    const float cx = std::cos(half.x);
    const float cy = std::cos(half.y);
    const float cz = std::cos(half.z);

    // Apply X, Y and Z rotations in order to a column vector.
    return {cx * cy * cz + sx * sy * sz,
            sx * cy * cz - cx * sy * sz,
            cx * sy * cz + sx * cy * sz,
            cx * cy * sz - sx * sy * cz};
}

inline Quat Slerp(const Quat& start, Quat end, float t) {
    float cosine = Dot(start, end);
    // Opposite signs represent the same orientation. Use the shorter arc.
    if (cosine < 0.0f) {
        end = {-end.w, -end.x, -end.y, -end.z};
        cosine = -cosine;
    }

    float start_weight = 1.0f - t;
    float end_weight = t;
    if (cosine < 1.0f - std::numeric_limits<float>::epsilon()) {
        const float angle = std::acos(cosine);
        const float inverse_sine = 1.0f / std::sin(angle);
        start_weight = std::sin(start_weight * angle) * inverse_sine;
        end_weight = std::sin(end_weight * angle) * inverse_sine;
    }

    return Normalize(Quat{
        start.w * start_weight + end.w * end_weight,
        start.x * start_weight + end.x * end_weight,
        start.y * start_weight + end.y * end_weight,
        start.z * start_weight + end.z * end_weight
    });
}

}

#endif // !Quaternion_hpp
