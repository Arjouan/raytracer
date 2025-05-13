/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** IPrimitive
*/

#pragma once

#include "core/Ray.hpp"
#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "materials/IMaterial.hpp"
#include <optional>

struct HitRecord {
    float t; // distance au point d'intersection
    Vector3D point;
    Vector3D normal;
    const IMaterial* material;
};

class IPrimitive {
public:
    virtual ~IPrimitive() = default;
    virtual std::optional<HitRecord> intersect(const Ray& ray) const = 0;
};
