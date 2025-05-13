/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Scene
*/

#include "core/Scene.hpp"

Scene::Scene() : _ambientIntensity(0.2f) {}

void Scene::addPrimitive(std::shared_ptr<IPrimitive> primitive) {
    _primitives.push_back(primitive);
}

void Scene::addLight(std::shared_ptr<ILight> light) {
    _lights.push_back(light);
}

void Scene::setAmbientLight(float intensity) {
    _ambientIntensity = intensity;
}

Color Scene::traceRay(const Ray& ray) const {
    float closestT = std::numeric_limits<float>::max();
    const IMaterial* hitMaterial = nullptr;
    HitRecord closestHit;

    for (const auto& prim : _primitives) {
        auto hit = prim->intersect(ray);
        if (hit && hit->t < closestT) {
            closestT = hit->t;
            closestHit = *hit;
            hitMaterial = hit->material;
        }
    }

    if (!hitMaterial)
        return Color(0, 0, 0); // fond noir

    Color baseColor = hitMaterial->shade(1.0f);
    Color color = baseColor * _ambientIntensity;

    for (const auto& light : _lights) {
        color = color + light->computeLighting(closestHit.point, closestHit.normal, *this);
    }
        return color;
    }

const std::vector<std::shared_ptr<IPrimitive>>& Scene::getPrimitives() const {
    return _primitives;
}
