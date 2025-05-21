/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** HitRecord
*/

#pragma once

#include "core/Vector3D.hpp"
#include <memory>

class IMaterial;

struct HitRecord {
    float t;
    Vector3D point;
    Vector3D normal;
    std::shared_ptr<IMaterial> material;
};
