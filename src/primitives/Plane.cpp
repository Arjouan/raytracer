/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Plane
*/

#include "primitives/Plane.hpp"
#include <cmath>

Plane::Plane(const Vector3D& point, const Vector3D& normal, const IMaterial* material)
    : _point(point), _normal(normal.normalize()), _material(material) {}

std::optional<HitRecord> Plane::intersect(const Ray& ray) const {
    float denom = _normal.dot(ray.direction);
    if (std::fabs(denom) > 1e-6) { // Évite les divisions par zéro (ray parallèle au plan)
        float t = (_point - ray.origin).dot(_normal) / denom;
        if (t >= 0.001f) {
            Vector3D hitPoint = ray.pointAt(t);
            return HitRecord{t, hitPoint, _normal, _material};
        }
    }
    return std::nullopt;
}
