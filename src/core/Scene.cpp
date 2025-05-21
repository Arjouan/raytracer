/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Scene
*/

#include "core/Scene.hpp"
#include "materials/IMaterial.hpp"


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
    std::shared_ptr<IMaterial> hitMaterial = nullptr;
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

    // Teinte de base (couleur du matériau)
    Color baseColor = hitMaterial->shade(1.0f);

    // Lumière ambiante (uniforme)
    Color finalColor = baseColor * _ambientIntensity;

    // Lumières directionnelles
    for (const auto& light : _lights) {
        Color lightColor = light->computeLighting(closestHit.point, closestHit.normal, *this);
        finalColor = finalColor + (baseColor * lightColor);
    }

    finalColor.clamp(); // pour éviter les débordements
    return finalColor;
}


const std::vector<std::shared_ptr<IPrimitive>>& Scene::getPrimitives() const {
    return _primitives;
}

void Scene::setCamera(const std::shared_ptr<Camera>& camera) {
    _camera = camera;
}

std::shared_ptr<Camera> Scene::getCamera() const {
    return _camera;
}


void Scene::render(const std::string& filename, int width, int height) {
    std::ofstream file(filename);
    if (!file.is_open())
        return;

    file << "P3\n" << width << " " << height << "\n255\n";

    auto cam = getCamera();
    if (!cam)
        return;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float u = static_cast<float>(x) / (width - 1);
            float v = 1.0f - static_cast<float>(y) / height;
            Ray ray = cam->generateRay(u, v);
            Color col = traceRay(ray);
            col.clamp();
            file << static_cast<int>(col.r * 255) << " "
                 << static_cast<int>(col.g * 255) << " "
                 << static_cast<int>(col.b * 255) << "\n";
        }
    }
}