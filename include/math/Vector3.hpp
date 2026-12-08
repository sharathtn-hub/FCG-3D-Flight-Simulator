#pragma once

#include <cmath>

namespace FlightSim {

/**
 * @brief Vector3 - 3D Cartesian vector mathematics utility.
 */
class Vector3 {
public:
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};

    Vector3() = default;
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    // Arithmetic operators
    Vector3 operator+(const Vector3& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector3 operator-(const Vector3& v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vector3 operator-() const { return {-x, -y, -z}; }
    Vector3 operator*(float scalar) const { return {x * scalar, y * scalar, z * scalar}; }
    Vector3 operator/(float scalar) const {
        float inv = (scalar != 0.0f) ? (1.0f / scalar) : 0.0f;
        return {x * inv, y * inv, z * inv};
    }

    Vector3& operator+=(const Vector3& v) {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }
    Vector3& operator-=(const Vector3& v) {
        x -= v.x; y -= v.y; z -= v.z;
        return *this;
    }
    Vector3& operator*=(float scalar) {
        x *= scalar; y *= scalar; z *= scalar;
        return *this;
    }
    Vector3& operator/=(float scalar) {
        float inv = (scalar != 0.0f) ? (1.0f / scalar) : 0.0f;
        x *= inv; y *= inv; z *= inv;
        return *this;
    }

    // Geometric operations
    float length() const { return std::sqrt(x * x + y * y + z * z); }
    float lengthSquared() const { return x * x + y * y + z * z; }

    Vector3 normalized() const {
        float len = length();
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return {x * inv, y * inv, z * inv};
        }
        return {0.0f, 0.0f, 0.0f};
    }

    void normalize() {
        *this = normalized();
    }

    float dot(const Vector3& v) const {
        return x * v.x + y * v.y + z * v.z;
    }

    Vector3 cross(const Vector3& v) const {
        return {
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        };
    }

    // Static helpers
    static float dot(const Vector3& a, const Vector3& b) { return a.dot(b); }
    static Vector3 cross(const Vector3& a, const Vector3& b) { return a.cross(b); }
    static Vector3 lerp(const Vector3& a, const Vector3& b, float t) {
        return a + (b - a) * t;
    }
};

inline Vector3 operator*(float scalar, const Vector3& v) {
    return v * scalar;
}

} // namespace FlightSim
