/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** DirectionalLight
*/

#include "lights/DirectionalLight.hpp"
#include "core/Ray.hpp"
#include "core/Scene.hpp"

DirectionalLight::DirectionalLight(const Vector3D& direction, float intensity, const Color& color)
    : _direction(direction.normalize()), _intensity(intensity), _color(color) {}

Color DirectionalLight::computeLighting(const Vector3D& point, const Vector3D& normal, const Scene& scene) const {
    Ray shadowRay(point + normal * 0.001f, -_direction);

    for (const auto& prim : scene.getPrimitives()) {
        auto hit = prim->intersect(shadowRay);
        if (hit && hit->t > 0.001f)
            return Color(0, 0, 0); // ombré
    }

    float dot = std::max(0.f, normal.dot(-_direction));
    return _color * (_intensity * dot);
}

