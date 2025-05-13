/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** ILight
*/

#pragma once

#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "primitives/IPrimitive.hpp"
#include <vector>
class Scene;

class ILight {
public:
    virtual ~ILight() = default;
    virtual Color computeLighting(const Vector3D& point,
                                   const Vector3D& normal,
                                   const Scene& scene) const = 0;
};
