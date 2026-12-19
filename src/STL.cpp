#include "STL.hpp"
#include "STLLoader.hpp"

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
}

bool STL::hit(const Ray &ray, const Interval &ray_interval, HitRecord &rec) const
{
    HitRecord tmp;

    for (const auto &tri : triangles)
    {
        if (tri.hit(ray, ray_interval, tmp))
        {
            rec = tmp;
            return true;
        }
    }

    return false;
}
Eigen::AlignedBox3d STL::bounding_box() const
{
    return this->bbox;
};

STL::~STL() {};