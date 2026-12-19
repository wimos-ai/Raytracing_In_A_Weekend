#include "Shapes.hpp"
#include <vector>
#include <span>

class STL : public Shape
{
public:
    STL(const char *file_name, Material *mat);

    virtual bool hit(const Ray &ray, const Interval &ray_interval, HitRecord &rec) const override;

    virtual Eigen::AlignedBox3d bounding_box() const override;

    ~STL() override;

private:
    std::vector<Triangle> triangles;
    Eigen::AlignedBox3d bbox;
    Material *mat;
    std::string name;
};