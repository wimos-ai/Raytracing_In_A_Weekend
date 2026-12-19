#include "STL.hpp"
#include "STLLoader.hpp"
#include "Utility.hpp"

namespace
{
    struct STLRayIntersector
    {
        const Ray &ray;
        Interval interval;
        HitRecord &rec;

        double closest_so_far;
        bool hit_something = false;

        bool intersectVolume(const Eigen::AlignedBox3d &box) const
        {
            return ray_intersect_aabb(box, ray, interval, closest_so_far);
        }

        bool intersectObject(const Triangle *object)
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

STL::STL(const char *file_name, Material *mat_) : mat(mat_)
{
    auto stl = STLLoader::load_stl(file_name);
    name = std::move(stl.first);

    for (auto &tri : stl.second)
    {
        bbox.extend(tri.v1);
        bbox.extend(tri.v2);
        bbox.extend(tri.v3);

        triangles.emplace_back(tri.v1, tri.v2, tri.v3, mat);
    }

    build_bvh();
}

bool STL::hit(const Ray &ray, const Interval &ray_interval, HitRecord &rec) const
{

    if (!ray_intersect_aabb(this->bbox, ray, ray_interval))
    {
        return false;
    }

    STLRayIntersector intersector{
		ray,
		ray_interval,
		rec,
		ray_interval.max()};

	Eigen::BVIntersect(this->bvh, intersector);

	return intersector.hit_something;
}
Eigen::AlignedBox3d STL::bounding_box() const
{
    return this->bbox;
};

STL::~STL() {}

void STL::build_bvh()
{
    std::vector<const Triangle *> objects;
    std::vector<Eigen::AlignedBox3d> boxes;

    objects.reserve(this->triangles.size());
    boxes.reserve(this->triangles.size());

    for (const auto &shape : this->triangles)
    {
        objects.push_back(&shape);
        boxes.push_back(shape.bounding_box());
    }

    this->bvh = BVH(objects.begin(), objects.end(),
                    boxes.begin(), boxes.end());
};