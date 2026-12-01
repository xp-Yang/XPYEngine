#ifndef Vector_hpp
#define Vector_hpp

#include <algorithm>
#include <cmath>
#include <type_traits>
#include <vector>

struct Vec2 {
    float x{};
    float y{};

    constexpr Vec2() = default;
    explicit constexpr Vec2(float value) : Vec2(value, value) {}
    constexpr Vec2(float x, float y) : x(x), y(y) {}

    friend constexpr Vec2 operator+(const Vec2& a, const Vec2& b) {
        return {a.x + b.x, a.y + b.y};
    }

    friend constexpr Vec2 operator-(const Vec2& a, const Vec2& b) {
        return {a.x - b.x, a.y - b.y};
    }

    friend constexpr bool operator==(const Vec2& a, const Vec2& b) {
        return a.x == b.x && a.y == b.y;
    }

    friend constexpr bool operator!=(const Vec2& a, const Vec2& b) {
        return !(a == b);
    }
};

struct Vec4;

struct Vec3 {
    float x{};
    float y{};
    float z{};

    constexpr Vec3() = default;
    explicit constexpr Vec3(float value) : Vec3(value, value, value) {}
    constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    explicit constexpr Vec3(const Vec4& value);

    constexpr Vec3& operator+=(const Vec3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    constexpr Vec3& operator-=(const Vec3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    constexpr Vec3& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    constexpr Vec3& operator/=(float scalar) {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    friend constexpr Vec3 operator+(Vec3 a, const Vec3& b) { return a += b; }
    friend constexpr Vec3 operator-(Vec3 a, const Vec3& b) { return a -= b; }
    friend constexpr Vec3 operator/(Vec3 v, float scalar) { return v /= scalar; }

    friend constexpr Vec3 operator-(const Vec3& v) {
        return {-v.x, -v.y, -v.z};
    }

    friend constexpr Vec3 operator*(Vec3 v, float scalar) { return v *= scalar; }
    friend constexpr Vec3 operator*(float scalar, const Vec3& v) { return v * scalar; }

    friend constexpr bool operator==(const Vec3& a, const Vec3& b) {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    }
};

struct Vec4 {
    float x{};
    float y{};
    float z{};
    float w{};

    constexpr Vec4() = default;
    explicit constexpr Vec4(float value) : Vec4(value, value, value, value) {}
    constexpr Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    constexpr Vec4(const Vec3& xyz, float w) : Vec4(xyz.x, xyz.y, xyz.z, w) {}

    friend constexpr Vec4 operator+(const Vec4& a, const Vec4& b) {
        return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
    }

    friend constexpr Vec4 operator-(const Vec4& a, const Vec4& b) {
        return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
    }

    friend constexpr Vec4 operator*(const Vec4& v, float scalar) {
        return {v.x * scalar, v.y * scalar, v.z * scalar, v.w * scalar};
    }
};

constexpr Vec3::Vec3(const Vec4& value) : Vec3(value.x, value.y, value.z) {}

// Vertex attributes use tightly packed float components.
static_assert(sizeof(float) == 4);
static_assert(sizeof(Vec2) == 8);
static_assert(sizeof(Vec3) == 12);
static_assert(sizeof(Vec4) == 16);

static_assert(std::is_standard_layout_v<Vec2> && std::is_trivially_copyable_v<Vec2> &&
              alignof(Vec2) == alignof(float));
static_assert(std::is_standard_layout_v<Vec3> && std::is_trivially_copyable_v<Vec3> &&
              alignof(Vec3) == alignof(float));
static_assert(std::is_standard_layout_v<Vec4> && std::is_trivially_copyable_v<Vec4> &&
              alignof(Vec4) == alignof(float));

using Point3 = Vec3;
using Point4 = Vec4;
using Points3 = std::vector<Point3>;
using Points4 = std::vector<Point4>;

using Color3 = Vec3;
using Color4 = Vec4;

namespace Math {

namespace Constant {
    inline constexpr double PI = 3.1415926535897932385;
    inline constexpr double epsilon = 1e-6;
}

inline float rad2deg(float rad) { return rad * 180.0f / Constant::PI; }
inline float deg2rad(float deg) { return deg * Constant::PI / 180.0f; }

inline constexpr float Dot(const Vec2& a, const Vec2& b) {
    return a.x * b.x + a.y * b.y;
}

inline constexpr float Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr float Dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

template<typename Vec>
constexpr float Length(const Vec& v) {
    return std::sqrt(Dot(v, v));
}

inline constexpr Vec3 Cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x};
}

template<typename Vec>
constexpr Vec Normalize(const Vec& v) {
    const float length = Length(v);
    return length == 0.0f ? Vec{} : v * (1.0f / length);
}

inline constexpr Vec2 Min(const Vec2& a, const Vec2& b) {
    return {(std::min)(a.x, b.x), (std::min)(a.y, b.y)};
}

inline constexpr Vec2 Max(const Vec2& a, const Vec2& b) {
    return {(std::max)(a.x, b.x), (std::max)(a.y, b.y)};
}

inline constexpr Vec3 Min(const Vec3& a, const Vec3& b) {
    return {(std::min)(a.x, b.x), (std::min)(a.y, b.y), (std::min)(a.z, b.z)};
}

inline constexpr Vec3 Max(const Vec3& a, const Vec3& b) {
    return {(std::max)(a.x, b.x), (std::max)(a.y, b.y), (std::max)(a.z, b.z)};
}

template<typename Vec>
constexpr Vec Clamp(const Vec& v, const Vec& lower, const Vec& upper) {
    return Min(Max(v, lower), upper);
}

template<typename Vec>
Vec Reflect(Vec v, Vec n) {
    return v + 2 * Dot(-v, n) * n;
}

}

#endif // !Vector_hpp

