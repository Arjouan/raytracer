/*
** EPITECH PROJECT, 2025
** Raytracer
** File description:
** Sphere
*/

#pragma once

#include "primitives/IPrimitive.hpp"
#include "core/Vector3D.hpp"
#include "materials/IMaterial.hpp"
#include <memory>

class Sphere : public IPrimitive {
public:
    Sphere(Vector3D center, float radius, std::shared_ptr<IMaterial> material);
    std::optional<HitRecord> intersect(const Ray& ray) const override;

private:
    Vector3D _center;
    float _radius;
    std::shared_ptr<IMaterial> _material;
};
