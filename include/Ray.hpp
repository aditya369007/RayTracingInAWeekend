//
// Created by aditya on 4/26/26.
//

#pragma once
#include "Vector.hpp"


template <Arithmetic T>
class Ray {

  public:
  Ray() = default;
  Ray(const point3<T>& origin, const Vec3<T>& direction) : origin_(origin), direction_(direction) {}

  const point3<T>& origin() const { return origin_; }
  const Vec3<T>& direction() const { return direction_; }

  point3<T> at(T t) const { return origin_ + direction_ * t; }


private:
  point3<T> origin_;
  Vec3<T> direction_;


};

