/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Cone
*/

#include "primitives/Cone.hpp"
#include <cmath>
#include <limits>

Cone::Cone(Vector3D origin, float radius, float height, std::shared_ptr<IMaterial> material)
    : _origin(origin), _radius(radius), _height(height), _material(std::move(material)) {}

std::optional<HitRecord> Cone::intersect(const Ray& ray) const {
    Vector3D dir = ray.direction;
    Vector3D co = ray.origin - _origin;

    float k = (_radius / _height) * (_radius / _height);
    float dx = dir.x, dy = dir.y, dz = dir.z;
    float ox = co.x, oy = co.y, oz = co.z;

    float a = dx*dx + dz*dz - k * dy*dy;
    float b = 2 * (dx*ox + dz*oz - k * dy*oy);
    float c = ox*ox + oz*oz - k * oy*oy;

    float discriminant = b*b - 4*a*c;
    if (discriminant < 0)
        return std::nullopt;

    float sqrtDisc = std::sqrt(discriminant);
    float t1 = (-b - sqrtDisc) / (2 * a);
    float t2 = (-b + sqrtDisc) / (2 * a);

    float t = (t1 > 0) ? t1 : t2;
    if (t < 0)
        return std::nullopt;

    Vector3D point = ray.pointAt(t);
    float y = point.y - _origin.y;

    //  On valide les intersections entre apex et hauteur (vers le haut)
    if (y < 0 || y > _height)
        return std::nullopt;

    // Normale orientée vers l'extérieur du cône (vers le haut)
    Vector3D normal = point - _origin;
    normal.y = -(_radius / _height) * std::sqrt(normal.x * normal.x + normal.z * normal.z);
    normal = normal.normalize();

    return HitRecord{t, point, normal, _material};
}
