/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** AmbientLight
*/

#include "lights/AmbientLight.hpp"

AmbientLight::AmbientLight(const Color &color, float intensity)
    : _color(color), _intensity(intensity) {}

Color AmbientLight::computeLighting(const Vector3D &, const Vector3D &, const Scene &) const {
    return _color * _intensity;
}
