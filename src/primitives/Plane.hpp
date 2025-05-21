/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Plane
*/

#pragma once

#include "primitives/IPrimitive.hpp"

class Plane : public IPrimitive {
public:
    Plane(const Vector3D& point, const Vector3D& normal, std::shared_ptr<IMaterial> material);

    std::optional<HitRecord> intersect(const Ray& ray) const override;

private:
    Vector3D _point;       // Un point sur le plan
    Vector3D _normal;      // Normale du plan (doit être normalisée)
    std::shared_ptr<IMaterial> _material;

};
