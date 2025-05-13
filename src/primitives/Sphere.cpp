/*
** EPITECH PROJECT, 2025
** Raytracer
** File description:
** Sphere
*/

#include "primitives/Sphere.hpp"
#include <cmath>

Sphere::Sphere(Vector3D center, float radius, const IMaterial* material)
    : _center(center), _radius(radius), _material(material) {}

std::optional<HitRecord> Sphere::intersect(const Ray& ray) const {
    Vector3D oc = ray.origin - _center;
    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - _radius * _radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return std::nullopt;

    float sqrt_disc = std::sqrt(discriminant);
    float t1 = (-b - sqrt_disc) / (2.0f * a);
    float t2 = (-b + sqrt_disc) / (2.0f * a);

    float t = t1;
    if (t < 0) t = t2;
    if (t < 0) return std::nullopt;

    Vector3D point = ray.pointAt(t);
    Vector3D normal = (point - _center).normalize();

    return HitRecord{t, point, normal, _material};
}
