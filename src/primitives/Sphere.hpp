/*
** EPITECH PROJECT, 2025
** Raytracer
** File description:
** Sphere
*/

#pragma once

#include "primitives/IPrimitive.hpp"

class Sphere : public IPrimitive {
public:
    Sphere(Vector3D center, float radius, const IMaterial* material);

    std::optional<HitRecord> intersect(const Ray& ray) const override;

private:
    Vector3D _center;
    float _radius;
    const IMaterial* _material;
};
