#include "HittableScene.hpp"

namespace
{
	struct RayIntersector
	{
		const Ray &ray;
		Interval interval;
		HitRecord &rec;

		double closest_so_far;
		bool hit_something = false;

		bool intersectVolume(const Eigen::AlignedBox3d &box) const
		{
			// Ray-AABB intersection using the slab method.
			double t_min = interval.min();
			double t_max = closest_so_far;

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

		bool intersectObject(const Shape *object)
		{
			HitRecord tmp_rec;

			if (object->hit(ray, Interval(interval.min(), closest_so_far), tmp_rec))
			{
				hit_something = true;

				if (tmp_rec.t < closest_so_far)
				{
					closest_so_far = tmp_rec.t;
					rec = tmp_rec;
				}
			}

			// Don't terminate: we want the closest intersection.
			return false;
		}
	};
}

void HittableScene::build()
{
	std::vector<const Shape *> objects;
	std::vector<Eigen::AlignedBox3d> boxes;

	objects.reserve(m_shapes.size());
	boxes.reserve(m_shapes.size());

	for (const auto &shape : m_shapes)
	{
		objects.push_back(shape.get());
		boxes.push_back(shape->bounding_box());
	}

	m_bvh = BVH(objects.begin(), objects.end(),
				boxes.begin(), boxes.end());
}

bool HittableScene::hit(const Ray &ray, const Interval &ray_interval, HitRecord &rec) const
{
	RayIntersector intersector{
		ray,
		ray_interval,
		rec,
		ray_interval.max()};

	Eigen::BVIntersect(m_bvh, intersector);

	return intersector.hit_something;
}

Eigen::AlignedBox3d HittableScene::bounding_box() const
{
    return Eigen::AlignedBox3d();
}
