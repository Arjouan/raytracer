/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Camera
*/

#include "camera/Camera.hpp"
#include <cmath>

Camera::Camera(const Vector3D& position, const Vector3D& lookAt, float fov, int width, int height)
    : _origin(position), _width(width), _height(height)
{
    Vector3D forward = (lookAt - position).normalize();
    // Looking straight up or down needs another reference than the vertical axis
    Vector3D reference = std::fabs(forward.y) > 0.999f ? Vector3D(0, 0, -1) : Vector3D(0, 1, 0);
    Vector3D right = forward.cross(reference).normalize();
    Vector3D up = right.cross(forward);

    float aspectRatio = static_cast<float>(width) / height;
    float theta = fov * M_PI / 180.0f;
    float halfHeight = tan(theta / 2);
    float halfWidth = aspectRatio * halfHeight;

    _horizontal = right * (2.0f * halfWidth);
    _vertical = up * (2.0f * halfHeight);
    _lowerLeftCorner = _origin + forward - _horizontal * 0.5f - _vertical * 0.5f;
}


Ray Camera::getRay(float u, float v) const {
    return Ray(_origin, _lowerLeftCorner + _horizontal * u + _vertical * v - _origin);
}

Ray Camera::generateRay(float u, float v) const {
    Vector3D pixelDirection = (_lowerLeftCorner + _horizontal * u + _vertical * v - _origin).normalize();
    return Ray(_origin, pixelDirection);
}

Vector3D Camera::getPosition() const {
    return _origin;
}

int Camera::getWidth() const {
    return _width;
}

int Camera::getHeight() const {
    return _height;
}
