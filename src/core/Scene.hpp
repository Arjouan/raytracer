/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Scene
*/

#pragma once

#include <vector>
#include <memory>
#include <fstream>
#include "primitives/IPrimitive.hpp"
#include "lights/ILight.hpp"
#include "camera/Camera.hpp"
#include "core/Color.hpp"

class Scene {
public:
    Scene();

    void addPrimitive(std::shared_ptr<IPrimitive> primitive);
    void addLight(std::shared_ptr<ILight> light);
    void setAmbientLight(float intensity);
    void setCamera(const std::shared_ptr<Camera>& camera);
    void render(const std::string& filename, int width, int height);
    std::shared_ptr<Camera> getCamera() const;

    Color traceRay(const Ray& ray) const;

    const std::vector<std::shared_ptr<IPrimitive>>& getPrimitives() const;

private:
    std::vector<std::shared_ptr<IPrimitive>> _primitives;
    std::vector<std::shared_ptr<ILight>> _lights;
    float _ambientIntensity;
    std::shared_ptr<Camera> _camera;
};
