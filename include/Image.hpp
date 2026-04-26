#pragma once
#include <Color.hpp>
#include <iostream>

class Image {
 public:
  explicit Image(const int width = 256, const int height = 256)
      : width(width), height(height) {}

  void renderImage() const {
    printImageHeader();
    for (int y = 0; y < height; y++) {
      std::clog << "\rScanlines remaining: " << (height - y) << ' '
                << std::flush;
      for (int x = 0; x < width; x++) {
        auto pixel_color = color<double>(
            static_cast<double>(x) / (width - 1),
            static_cast<double>(y) / (height - 1),
            0.0);

        write_color(std::cout, pixel_color);
      }
    }
    std::clog << "\rDone.                 \n";
  }

 private:
  int width = 256;
  int height = 256;
  static constexpr double b = 0.0;
  static constexpr int ib = static_cast<int>(b * 255.99);
  void printImageHeader() const {
    std::cout << "P3\n" << width << ' ' << height << "\n255\n";
  }
};