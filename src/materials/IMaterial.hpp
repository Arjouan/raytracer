/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** IMaterial
*/

#pragma once

#include "core/Color.hpp"

class IMaterial {
public:
    virtual ~IMaterial() = default;
    virtual Color shade(float ambientIntensity) const = 0;
};
