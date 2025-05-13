/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** HitRecord
*/

#pragma once

#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "materials/IMaterial.hpp"

struct HitRecord {
    float t;
    Vector3D point;
    Vector3D normal;
    const IMaterial* material;
};
