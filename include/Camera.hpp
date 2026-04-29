//
// Created by aditya on 4/28/26.
//

#pragma once
#include "Vector.hpp"
#include "Ray.hpp"

class Camera {
 public:
  Camera(const double viewport_width, const double viewport_height,
         const int image_width, const int image_height,
         const double focal_length)
      : viewport_width_(viewport_width),
        viewport_height_(viewport_height),
        focal_length_(focal_length) {
    viewport_u_ = {viewport_width, 0, 0};
    viewport_v_ = {0, -viewport_height, 0};
    pixel_delta_u_ = viewport_u_ / image_width;
    pixel_delta_v_ = (viewport_v_ / image_height);
    viewport_upper_left_ = camera_center_
                             - Vec3<double>(0, 0, focal_length) - viewport_u_/2 - viewport_v_/2;
    pixel00_loc_ = viewport_upper_left_ + 0.5 * (pixel_delta_u_ + pixel_delta_v_);

  }

  [[nodiscard]] Ray<double> get_ray(const int i, const int j) const {
    const auto pixel_center = pixel00_loc_ + pixel_delta_u_ * i + pixel_delta_v_ * j;
    const auto ray_direction = pixel_center - camera_center_;
    return {camera_center_, ray_direction};
  }


 private:
  double viewport_width_;
  double viewport_height_;
  double focal_length_;
  Vec3<double> camera_center_{0, 0, 0};
  Vec3<double> viewport_u_{0, 0, 0};
  Vec3<double> viewport_v_{0, 0, 0};
  Vec3<double> pixel_delta_u_{0, 0, 0};
  Vec3<double> pixel_delta_v_{0, 0, 0};
  Vec3<double> viewport_upper_left_{0, 0, 0};
  Vec3<double> pixel00_loc_{0, 0, 0};




};
