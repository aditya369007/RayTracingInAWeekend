#pragma once
#include <cstddef>
#include <ostream>
#include <vector>

#include "Color.hpp"

class Image {
 public:
  explicit Image(const int width = 256, const int height = 256)
      : width_(width),
        height_(height),
        pixels_(static_cast<std::size_t>(width) * height) {}

  [[nodiscard]] int width() const { return width_; }
  [[nodiscard]] int height() const { return height_; }

  color<double>& at(const int x, const int y) { return pixels_[y * width_ + x]; }
  [[nodiscard]] const color<double>& at(const int x, const int y) const {
    return pixels_[y * width_ + x];
  }

 private:
  int width_;
  int height_;
  std::vector<color<double>> pixels_;
};

inline void write_ppm(std::ostream& out, const Image& image) {
  out << "P3\n" << image.width() << ' ' << image.height() << "\n255\n";
  for (int y = 0; y < image.height(); ++y) {
    for (int x = 0; x < image.width(); ++x) {
      write_color(out, image.at(x, y));
    }
  }
}
