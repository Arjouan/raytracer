/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** IPrimitive
*/

#pragma once

#include "core/Ray.hpp"
#include "core/HitRecord.hpp"
#include <optional>

class IPrimitive {
public:
    virtual ~IPrimitive() = default;
    virtual std::optional<HitRecord> intersect(const Ray& ray) const = 0;
};
