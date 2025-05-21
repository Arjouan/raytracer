/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Cylinder
*/

#include "primitives/Cylinder.hpp"
#include <cmath>
#include <limits>

Cylinder::Cylinder(const Vector3D& center, float radius, float height, std::shared_ptr<IMaterial> material)
    : _origin(center), _radius(radius), _height(height), _material(std::move(material)) {}

std::optional<HitRecord> Cylinder::intersect(const Ray& ray) const {
    Vector3D oc = ray.origin - _origin;
    float a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;
    float b = 2 * (oc.x * ray.direction.x + oc.z * ray.direction.z);
    float c = oc.x * oc.x + oc.z * oc.z - _radius * _radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return std::nullopt;

    float sqrtDisc = std::sqrt(discriminant);
    float t0 = (-b - sqrtDisc) / (2.0f * a);
    float t1 = (-b + sqrtDisc) / (2.0f * a);
    float t = t0;

    if (t < 0)
        t = t1;
    if (t < 0)
        return std::nullopt;

    Vector3D point = ray.pointAt(t);
    float y = point.y - _origin.y;
    if (y < 0 || y > _height)
        return std::nullopt;

    Vector3D normal = Vector3D(point.x - _origin.x, 0, point.z - _origin.z).normalize();

    return HitRecord{t, point, normal, _material};
}
