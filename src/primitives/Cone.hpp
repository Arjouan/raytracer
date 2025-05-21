/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Cone
*/

#pragma once

#include "primitives/IPrimitive.hpp"
#include "core/Vector3D.hpp"
#include "core/Ray.hpp"
#include "core/HitRecord.hpp"
#include "materials/IMaterial.hpp"

class Cone : public IPrimitive {
public:
    Cone(Vector3D origin, float radius, float height, std::shared_ptr<IMaterial> material);
    std::optional<HitRecord> intersect(const Ray& ray) const override;

private:
    Vector3D _origin;
    float _radius;
    float _height;
    std::shared_ptr<IMaterial> _material;
};
