/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Ray
*/

#include "core/Ray.hpp"

Ray::Ray() : origin(0, 0, 0), direction(0, 0, -1) {}

Ray::Ray(const Vector3D& origin, const Vector3D& direction) 
    : origin(origin), direction(direction.normalize()) {}

Vector3D Ray::pointAt(float t) const {
    return origin + direction * t;
}
