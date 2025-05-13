/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** AmbientLight
*/

#pragma once

#include "lights/ILight.hpp"
#include "core/Color.hpp"

class AmbientLight : public ILight {
public:
    AmbientLight(const Color &color, float intensity);

    Color computeLighting(const Vector3D &point, const Vector3D &normal, const Scene &scene) const override;

private:
    Color _color;
    float _intensity;
};
