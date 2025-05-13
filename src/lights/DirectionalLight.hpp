/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** DirectionalLight
*/

#pragma once

#include "lights/ILight.hpp"
#include "core/Color.hpp"
#include "core/Vector3D.hpp"

class DirectionalLight : public ILight {
public:
    DirectionalLight(const Vector3D& direction, float intensity, const Color& color = Color(255, 255, 255));
    Color computeLighting(const Vector3D& point, const Vector3D& normal, const Scene& scene) const override;

private:
    Vector3D _direction;
    float _intensity;
    Color _color;
};
