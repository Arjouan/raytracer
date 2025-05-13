/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** TranslatedPrimitive
*/

#pragma once

#include "primitives/IPrimitive.hpp"
#include "core/Vector3D.hpp"
#include <memory>

class TranslatedPrimitive : public IPrimitive {
public:
    TranslatedPrimitive(std::shared_ptr<IPrimitive> primitive, const Vector3D& offset);

    std::optional<HitRecord> intersect(const Ray& ray) const override;

private:
    std::shared_ptr<IPrimitive> _primitive;
    Vector3D _offset;
};
