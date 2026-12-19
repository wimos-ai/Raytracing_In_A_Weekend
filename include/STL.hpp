#include "Shapes.hpp"
#include <vector>
#include <span>

#include <unsupported/Eigen/BVH>

class STL : public Shape
{
public:
    STL(const char *file_name, Material *mat);

    virtual bool hit(const Ray &ray, const Interval &ray_interval, HitRecord &rec) const override;

    virtual Eigen::AlignedBox3d bounding_box() const override;

    ~STL() override;

private:
    using BVH = Eigen::KdBVH<double, 3, const Triangle *>;

    void build_bvh();

private:
    std::vector<Triangle> triangles;
    BVH bvh;
    Eigen::AlignedBox3d bbox;
    Material *mat;
    std::string name;
};