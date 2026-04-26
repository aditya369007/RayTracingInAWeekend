#include <iostream>

#include "Image.hpp"

int main() {
  Image img(256, 256);

  for (int y = 0; y < img.height(); ++y) {
    std::clog << "\rScanlines remaining: " << (img.height() - y) << ' '
              << std::flush;
    for (int x = 0; x < img.width(); ++x) {
      img.at(x, y) =
          color<double>(static_cast<double>(x) / (img.width() - 1),
                        static_cast<double>(y) / (img.height() - 1), 0.0);
    }
  }
  std::clog << "\rDone.                 \n";

  write_ppm(std::cout, img);
  return 0;
}
