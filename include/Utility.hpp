#pragma once
#include <limits>
#include <Eigen/Dense>

#include "Interval.hpp"
#include "Ray.hpp"

bool ray_intersect_aabb(const Eigen::AlignedBox3d &box, const Ray &ray, const Interval &interval, double max = std::numeric_limits<double>::infinity());