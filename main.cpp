#include <iostream>

#include "Camera.hpp"
#include "Color.hpp"
#include "Image.hpp"
#include "Ray.hpp"

color<double> ray_color(const Ray<double>& ray) {
  const auto unit_direction = unit_vector(ray.direction());
  const auto a = 0.5 * (unit_direction.y() + 1.0);
  return (1.0 - a) * color<double>(1, 1, 1) + a * color<double>(0.5, 0.7, 1.0);
}

int main() {
  constexpr auto aspect_ratio = 16.0 / 9.0;
  constexpr int image_width = 400;
  int image_height = static_cast<int>(image_width / aspect_ratio);
  image_height = (image_height < 1) ? 1 : image_height;

  Image img(image_width, image_height);
  constexpr auto focal_length = 1.0;
  constexpr auto viewport_height = 2.0;
  const auto viewport_width =
      viewport_height * (static_cast<double>(image_width) / image_height);

  const Camera camera(viewport_width, viewport_height, image_width, image_height,
                focal_length);

  for (int y = 0; y < img.height(); ++y) {
    std::clog << "\rScanlines remaining: " << (img.height() - y) << ' '
              << std::flush;
    for (int x = 0; x < img.width(); ++x) {
      const auto ray = camera.get_ray(x, y);
      const auto color_at_intersection = ray_color(ray);

      img.at(x, y) = color_at_intersection;
    }
  }
  std::clog << "\rDone.                 \n";

  write_ppm(std::cout, img);
  return 0;
}
