#include "Utility.hpp"

bool ray_intersect_aabb(const Eigen::AlignedBox3d &box, const Ray &ray, const Interval &interval, double max)
{
    // Ray-AABB intersection using the slab method.
    double t_min = interval.min();
    double t_max = max;

    const auto &origin = ray.origin();
    const auto &direction = ray.direction();

    for (int i = 0; i < 3; ++i)
    {
        if (std::abs(direction[i]) < 1e-12)
        {
            if (origin[i] < box.min()[i] ||
                origin[i] > box.max()[i])
                return false;

            continue;
        }

        double t0 = (box.min()[i] - origin[i]) / direction[i];
        double t1 = (box.max()[i] - origin[i]) / direction[i];

        if (t0 > t1)
            std::swap(t0, t1);

        t_min = std::max(t_min, t0);
        t_max = std::min(t_max, t1);

        if (t_max < t_min)
            return false;
    }

    return true;
}