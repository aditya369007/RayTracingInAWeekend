#pragma once

#include <array>
#include <cmath>
#include <concepts>
#include <ostream>

template <typename T>
  requires std::is_arithmetic_v<T>
class Vec3 {
 public:
  Vec3() : v{0, 0, 0} {}
  Vec3(T x, T y, T z) : v{x, y, z} {}
  auto operator<=>(const Vec3& v) const = default;
  T x() const { return v[0]; }
  T y() const { return v[1]; }
  T z() const { return v[2]; }

  Vec3 operator-() const { return Vec3(-v[0], -v[1], -v[2]); }
  T operator[](int i) const { return v[i]; }

  Vec3& operator+=(const Vec3& vector) {
    v[0] += vector.x();
    v[1] += vector.y();
    v[2] += vector.z();
    return *this;
  }

  Vec3& operator*=(T t) {
    v[0] *= t;
    v[1] *= t;
    v[2] *= t;
    return *this;
  }

  Vec3& operator/=(T t) {
    v[0] /= t;
    v[1] /= t;
    v[2] /= t;
    return *this;
  }

  T length() const { return std::sqrt(length_squared()); }

  T length_squared() const {
    return {v[0] * v[0] + v[1] * v[1] + v[2] * v[2]};
  }

 private:
  std::array<T, 3> v;
};

template <typename T>
  requires std::is_arithmetic_v<T>
using point3 = Vec3<T>;

template <typename T>
  requires std::is_arithmetic_v<T>
std::ostream& operator<<(std::ostream& out, const Vec3<T>& vec3) {
  return out << vec3.x() << ',' << vec3.y() << ',' << vec3.z();
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator+(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() + v.x(), u.y() + v.y(), u.z() + v.z());
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator-(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() - v.x(), u.y() - v.y(), u.z() - v.z());
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator*(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() * v.x(), u.y() * v.y(), u.z() * v.z());
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator*(T t, const Vec3<T>& v) {
  return Vec3<T>(t * v.x(), t * v.y(), t * v.z());
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator*(const Vec3<T>& v, T t) {
  return t * v;
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> operator/(const Vec3<T>& v, T t) {
  return v * (T{1} / t);
}

template <typename T>
  requires std::is_arithmetic_v<T>
T dot(const Vec3<T>& u, const Vec3<T>& v) {
  return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> cross(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.y() * v.z() - u.z() * v.y(),
                 u.z() * v.x() - u.x() * v.z(),
                 u.x() * v.y() - u.y() * v.x());
}

template <typename T>
  requires std::is_arithmetic_v<T>
Vec3<T> unit_vector(const Vec3<T>& v) { return v / v.length(); }
