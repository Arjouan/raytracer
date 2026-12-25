/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Camera
*/

#pragma once

#include "core/Vector3D.hpp"
#include "core/Ray.hpp"

class Camera {
public:
    Camera(const Vector3D& position, const Vector3D& lookAt, float fov, int width, int height);

    Ray getRay(float u, float v) const;
    Ray generateRay(float u, float v) const;
    Vector3D getPosition() const;
    int getWidth() const;
    int getHeight() const;

private:
    Vector3D _origin;
    Vector3D _lowerLeftCorner;
    Vector3D _horizontal;
    Vector3D _vertical;
    int _width;
    int _height;
};
