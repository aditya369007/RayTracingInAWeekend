#pragma once

#include <array>
#include <cmath>
#include <concepts>
#include <ostream>
#include <type_traits>

template <typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

template <Arithmetic T>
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
  T& operator[](int i) { return v[i]; }

  Vec3& operator+=(const Vec3& other) {
    v[0] += other.v[0];
    v[1] += other.v[1];
    v[2] += other.v[2];
    return *this;
  }

  Vec3& operator*=(T t) {
    v[0] *= t;
    v[1] *= t;
    v[2] *= t;
    return *this;
  }

  Vec3& operator/=(T t)
    requires std::floating_point<T>
  {
    v[0] /= t;
    v[1] /= t;
    v[2] /= t;
    return *this;
  }

  T length() const
    requires std::floating_point<T>
  {
    return std::sqrt(length_squared());
  }

  T length_squared() const { return v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; }

 private:
  std::array<T, 3> v;
};

template <Arithmetic T>
using point3 = Vec3<T>;

template <Arithmetic T>
std::ostream& operator<<(std::ostream& out, const Vec3<T>& vec3) {
  return out << vec3.x() << ',' << vec3.y() << ',' << vec3.z();
}

template <Arithmetic T>
Vec3<T> operator+(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() + v.x(), u.y() + v.y(), u.z() + v.z());
}

template <Arithmetic T>
Vec3<T> operator-(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() - v.x(), u.y() - v.y(), u.z() - v.z());
}

template <Arithmetic T>
Vec3<T> operator*(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.x() * v.x(), u.y() * v.y(), u.z() * v.z());
}

template <Arithmetic T, Arithmetic U>
Vec3<T> operator*(U t, const Vec3<T>& v) {
  const auto s = static_cast<T>(t);
  return Vec3<T>(s * v.x(), s * v.y(), s * v.z());
}

template <Arithmetic T, Arithmetic U>
Vec3<T> operator*(const Vec3<T>& v, U t) {
  return t * v;
}

template <std::floating_point T, Arithmetic U>
Vec3<T> operator/(const Vec3<T>& v, U t) {
  return v * (T{1} / static_cast<T>(t));
}

template <Arithmetic T>
T dot(const Vec3<T>& u, const Vec3<T>& v) {
  return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
}

template <Arithmetic T>
Vec3<T> cross(const Vec3<T>& u, const Vec3<T>& v) {
  return Vec3<T>(u.y() * v.z() - u.z() * v.y(), u.z() * v.x() - u.x() * v.z(),
                 u.x() * v.y() - u.y() * v.x());
}

template <Arithmetic T>
Vec3<T> unit_vector(const Vec3<T>& v) {
  return v / v.length();
}
