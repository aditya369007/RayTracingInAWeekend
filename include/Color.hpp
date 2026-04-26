//
// Created by aditya on 4/26/26.
//

#pragma once
#include <ostream>

#include "Vector.hpp"

template <Arithmetic T>
using color = Vec3<T>;

template <Arithmetic T>
void write_color(std::ostream& out, const color<T>& pixel_color) {
  auto r = pixel_color.x();
  auto g = pixel_color.y();
  auto b = pixel_color.z();

  // Translate the [0,1] component values to the byte range [0,255].
  const int rbyte = static_cast<int>(255.999 * r);
  const int gbyte = static_cast<int>(255.999 * g);
  const int bbyte = static_cast<int>(255.999 * b);

  // Write out the pixel color components.
  out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}
