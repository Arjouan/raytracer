/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Ray
*/

#pragma once

#include "core/Vector3D.hpp"

class Ray {
public:
    Vector3D origin;     // Point d'origine du rayon
    Vector3D direction;  // Direction du rayon (normalisée)

    Ray();
    Ray(const Vector3D& origin, const Vector3D& direction);
    
    // Calcule un point le long du rayon à une distance t de l'origine
    Vector3D pointAt(float t) const;
};