#include "primitives/Sphere.hpp"
#include <cmath>

Sphere::Sphere(Vector3D center, float radius, std::shared_ptr<IMaterial> material)
    : _center(center), _radius(radius), _material(std::move(material)) {}

std::optional<HitRecord> Sphere::intersect(const Ray& ray) const {
    Vector3D oc = ray.origin - _center;
    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - _radius * _radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return std::nullopt;

    float t = (-b - std::sqrt(discriminant)) / (2.0f * a);
    if (t < 0)
        t = (-b + std::sqrt(discriminant)) / (2.0f * a);
    if (t < 0)
        return std::nullopt;

    Vector3D hitPoint = ray.origin + ray.direction * t;
    Vector3D normal = (hitPoint - _center).normalize();

    return HitRecord{t, hitPoint, normal, _material};
}
