/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** TranslatedPrimitive
*/

#include "primitives/TranslatedPrimitive.hpp"

TranslatedPrimitive::TranslatedPrimitive(std::shared_ptr<IPrimitive> primitive, const Vector3D& offset)
    : _primitive(primitive), _offset(offset) {}

std::optional<HitRecord> TranslatedPrimitive::intersect(const Ray& ray) const {
    Ray movedRay(ray.pointAt(0) - _offset, ray.direction);
    auto hit = _primitive->intersect(movedRay);
    if (!hit)
        return std::nullopt;

    hit->point = hit->point + _offset;
    return hit;
}
