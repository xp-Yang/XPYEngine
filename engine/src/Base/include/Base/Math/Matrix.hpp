#ifndef Matrix_hpp
#define Matrix_hpp

#include "Quaternion.hpp"
#include <cassert>
#include <cstddef>
#include <type_traits>

struct Mat4;

// Both matrix types store columns consecutively and use matrix[column][row].
struct Mat3 {
    static constexpr std::size_t element_count = 9;

    constexpr Mat3() = default;
    explicit constexpr Mat3(float diagonal)
        : Mat3({ diagonal, 0.0f, 0.0f },
            { 0.0f, diagonal, 0.0f },
            { 0.0f, 0.0f, diagonal }) {}

    constexpr Mat3(const Vec3& x, const Vec3& y, const Vec3& z)
        : m_values{ x.x, x.y, x.z, y.x, y.y, y.z, z.x, z.y, z.z } {}

    explicit constexpr Mat3(const Mat4& matrix);

    constexpr float* operator[](std::size_t column) {
        assert(column < 3);
        return m_values + 3 * column;
    }

    constexpr const float* operator[](std::size_t column) const {
        assert(column < 3);
        return m_values + 3 * column;
    }

    constexpr const float* data() const { return m_values; }

private:
    float m_values[element_count]{};
};

struct Mat4 {
    static constexpr std::size_t element_count = 16;

    constexpr Mat4() = default;
    explicit constexpr Mat4(float diagonal)
        : Mat4({diagonal, 0.0f, 0.0f, 0.0f},
               {0.0f, diagonal, 0.0f, 0.0f},
               {0.0f, 0.0f, diagonal, 0.0f},
               {0.0f, 0.0f, 0.0f, diagonal}) {}

    constexpr Mat4(const Vec4& x, const Vec4& y, const Vec4& z, const Vec4& w)
        : m_values{x.x, x.y, x.z, x.w, y.x, y.y, y.z, y.w,
                   z.x, z.y, z.z, z.w, w.x, w.y, w.z, w.w} {}

    explicit constexpr Mat4(const Mat3& matrix)
        : Mat4({matrix[0][0], matrix[0][1], matrix[0][2], 0.0f},
               {matrix[1][0], matrix[1][1], matrix[1][2], 0.0f},
               {matrix[2][0], matrix[2][1], matrix[2][2], 0.0f},
               {0.0f, 0.0f, 0.0f, 1.0f}) {}

    constexpr float* operator[](std::size_t column) {
        assert(column < 4);
        return m_values + 4 * column;
    }

    constexpr const float* operator[](std::size_t column) const {
        assert(column < 4);
        return m_values + 4 * column;
    }

    constexpr Vec4 column(std::size_t index) const {
        const float* values = (*this)[index];
        return {values[0], values[1], values[2], values[3]};
    }

    constexpr const float* data() const { return m_values; }

private:
    float m_values[element_count]{};
};

constexpr Mat3::Mat3(const Mat4& matrix)
    : Mat3({matrix[0][0], matrix[0][1], matrix[0][2]},
            {matrix[1][0], matrix[1][1], matrix[1][2]},
            {matrix[2][0], matrix[2][1], matrix[2][2]}) {}

static_assert(sizeof(Mat3) == 36);
static_assert(sizeof(Mat4) == 64);

static_assert(std::is_standard_layout_v<Mat3> && std::is_trivially_copyable_v<Mat3> &&
              alignof(Mat3) == alignof(float));
static_assert(std::is_standard_layout_v<Mat4> && std::is_trivially_copyable_v<Mat4> &&
              alignof(Mat4) == alignof(float));

inline constexpr Vec4 operator*(const Mat4& matrix, const Vec4& vector) {
    return (matrix.column(0) * vector.x + matrix.column(1) * vector.y) +
           (matrix.column(2) * vector.z + matrix.column(3) * vector.w);
}

inline constexpr Mat4 operator*(const Mat4& a, const Mat4& b) {
    return {a * b.column(0), a * b.column(1), a * b.column(2), a * b.column(3)};
}

namespace Math
{

    inline Mat4 LookAt(const Vec3& eye, const Vec3& center, const Vec3& up)
    {
        const Vec3 forward = Normalize(center - eye);
        const Vec3 right = Normalize(Cross(forward, up));
        const Vec3 camera_up = Cross(right, forward);
        return {
            {right.x, camera_up.x, -forward.x, 0.0f},
            {right.y, camera_up.y, -forward.y, 0.0f},
            {right.z, camera_up.z, -forward.z, 0.0f},
            {-Dot(right, eye), -Dot(camera_up, eye), Dot(forward, eye), 1.0f}
        };
    }

    // Right-handed OpenGL projection with NDC depth in [-1, 1].
    inline Mat4 Perspective(float fovy, float aspect_ratio, float zNear, float zFar)
    {
        const float tangent = std::tan(fovy * 0.5f);
        const float depth = zFar - zNear;
        Mat4 result;
        result[0][0] = 1.0f / (aspect_ratio * tangent);
        result[1][1] = 1.0f / tangent;
        result[2][2] = -(zFar + zNear) / depth;
        result[2][3] = -1.0f;
        result[3][2] = -(2.0f * zFar * zNear) / depth;
        return result;
    }

    inline Mat4 Ortho(float left, float right, float bottom, float top, float zNear, float zFar)
    {
        const float width = right - left;
        const float height = top - bottom;
        const float depth = zFar - zNear;
        Mat4 result(1.0f);
        result[0][0] = 2.0f / width;
        result[1][1] = 2.0f / height;
        result[2][2] = -2.0f / depth;
        result[3][0] = -(right + left) / width;
        result[3][1] = -(top + bottom) / height;
        result[3][2] = -(zFar + zNear) / depth;
        return result;
    }

    inline constexpr Mat4 Scale(const Vec3& scale)
    {
        Mat4 result(1.0f);
        result[0][0] = scale.x;
        result[1][1] = scale.y;
        result[2][2] = scale.z;
        return result;
    }

    inline constexpr Mat4 ToMatrix(const Quat& rotation)
    {
        const float xx = rotation.x * rotation.x;
        const float yy = rotation.y * rotation.y;
        const float zz = rotation.z * rotation.z;
        const float xy = rotation.x * rotation.y;
        const float xz = rotation.x * rotation.z;
        const float yz = rotation.y * rotation.z;
        const float wx = rotation.w * rotation.x;
        const float wy = rotation.w * rotation.y;
        const float wz = rotation.w * rotation.z;

        return {
            {1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy), 0.0f},
            {2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx), 0.0f},
            {2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy), 0.0f},
            {0.0f, 0.0f, 0.0f, 1.0f}
        };
    }

    inline Mat4 Rotate(float angle, const Vec3& axis)
    {
        const float half_angle = angle * 0.5f;
        const Vec3 imaginary = Normalize(axis) * std::sin(half_angle);
        return ToMatrix({std::cos(half_angle), imaginary.x, imaginary.y, imaginary.z});
    }

    inline constexpr Mat4 Translate(const Vec3& translation)
    {
        Mat4 result(1.0f);
        result[3][0] = translation.x;
        result[3][1] = translation.y;
        result[3][2] = translation.z;
        return result;
    }


    inline void ShearX();
    inline void ShearY();
    inline void ShearZ();

    template <typename Mat>
    Mat Inverse(const Mat& mat)
    {
        static_assert(
            std::is_same_v<Mat, Mat3> ||
            std::is_same_v<Mat, Mat4>,
            "Inverse only supports Mat3 and Mat4"
            );

        constexpr int N = std::is_same_v<Mat, Mat3> ? 3 : 4;

        // 构造增广矩阵 [A | I]
        double aug[N][2 * N] = {};

        for (int i = 0; i < N; ++i)
        {
            for (int j = 0; j < N; ++j)
            {
                aug[i][j] = mat[j][i];
                aug[i][j + N] = (i == j) ? 1.0 : 0.0;
            }
        }

        for (int i = 0; i < N; ++i)
        {
            // 1. 寻找当前列中绝对值最大的主元
            int pivot = i;

            for (int j = i + 1; j < N; ++j)
            {
                if (std::abs(aug[j][i]) >
                    std::abs(aug[pivot][i]))
                {
                    pivot = j;
                }
            }

            // 2. 判断矩阵是否不可逆
            if (aug[pivot][i] == 0.0)
            {
                throw std::domain_error(
                    "Matrix is singular"
                );
            }

            // 3. 交换行
            if (pivot != i)
            {
                for (int j = 0; j < 2 * N; ++j)
                {
                    std::swap(aug[i][j], aug[pivot][j]);
                }
            }

            // 4. 将主元归一化为 1
            double divisor = aug[i][i];

            for (int j = 0; j < 2 * N; ++j)
            {
                aug[i][j] /= divisor;
            }

            // 5. 将当前列其他元素消为 0
            for (int j = 0; j < N; ++j)
            {
                if (j == i)
                    continue;

                double factor = aug[j][i];

                for (int k = 0; k < 2 * N; ++k)
                {
                    aug[j][k] -= factor * aug[i][k];
                }
            }
        }

        // 从增广矩阵右半部分提取逆矩阵
        Mat result(0.0f);

        for (int i = 0; i < N; ++i)
        {
            for (int j = 0; j < N; ++j)
            {
                result[j][i] =
                    static_cast<float>(aug[i][j + N]);
            }
        }

        return result;
    }


    template <typename Mat>
    inline float Determinant(const Mat& matrix)
    {
        static_assert(
            std::is_same_v<Mat, Mat3> ||
            std::is_same_v<Mat, Mat4>,
            "Determinant only supports Mat3 and Mat4"
            );

        // 计算指定三行、三列构成的三阶行列式
        auto det3 = [&](int r0, int r1, int r2,
            int c0, int c1, int c2) -> double
            {
                double a = matrix[c0][r0];
                double b = matrix[c1][r0];
                double c = matrix[c2][r0];

                double d = matrix[c0][r1];
                double e = matrix[c1][r1];
                double f = matrix[c2][r1];

                double g = matrix[c0][r2];
                double h = matrix[c1][r2];
                double i = matrix[c2][r2];

                return a * (e * i - f * h)
                    - b * (d * i - f * g)
                    + c * (d * h - e * g);
            };

        if constexpr (std::is_same_v<Mat, Mat3>)
        {
            return static_cast<float>(
                det3(0, 1, 2, 0, 1, 2)
                );
        }
        else
        {
            // 沿第一行展开四阶行列式
            return static_cast<float>(
                matrix[0][0] * det3(1, 2, 3, 1, 2, 3)
                - matrix[1][0] * det3(1, 2, 3, 0, 2, 3)
                + matrix[2][0] * det3(1, 2, 3, 0, 1, 3)
                - matrix[3][0] * det3(1, 2, 3, 0, 1, 2)
                );
        }
    }

    inline void SVDDecomposition();

    inline void DecomposeMatrix(const Mat4& matrix, Mat4& translation, Mat4& rotation, Mat4& scale)
    {
        const Mat4 extracted_translation = Translate(Vec3(matrix.column(3)));
        Mat4 extracted_rotation;
        extracted_rotation[3][3] = 1.0f;
        Mat4 extracted_scale(1.0f);
        for (std::size_t column = 0; column < 3; ++column)
        {
            const float length = Length(matrix.column(column));
            extracted_scale[column][column] = length;
            if (length == 0.0f)
                continue;
            for (std::size_t row = 0; row < 3; ++row)
                extracted_rotation[column][row] = matrix[column][row] / length;
        }
        translation = extracted_translation;
        rotation = extracted_rotation;
        scale = extracted_scale;
    }

    inline Mat4 composeMatrix(const Vec3& scale, const Vec3& rotation_degrees, const Vec3& translation)
    {
        const Vec3 radians(deg2rad(rotation_degrees.x),
                           deg2rad(rotation_degrees.y),
                           deg2rad(rotation_degrees.z));
        Mat4 Rx = Math::Rotate(radians.x, Vec3(1.0f, 0.0f, 0.0f));
        Mat4 Ry = Math::Rotate(radians.y, Vec3(0.0f, 1.0f, 0.0f));
        Mat4 Rz = Math::Rotate(radians.z, Vec3(0.0f, 0.0f, 1.0f));
        Mat4 R = Rz * Ry * Rx;
        return Translate(translation) * R * Scale(scale);
    }

}

#endif
