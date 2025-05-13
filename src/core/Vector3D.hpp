/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Vector3D
*/

#pragma once

#include <iostream>
#include <cmath>

class Vector3D {
    public:
        float x, y, z;

        Vector3D();
        Vector3D(float x, float y, float z);

        Vector3D operator+(const Vector3D& other) const;
        Vector3D operator-(const Vector3D& other) const;
        Vector3D operator-() const; // opérateur unaire négatif
        Vector3D operator*(float scalar) const;
        Vector3D operator/(float scalar) const;

        float dot(const Vector3D& other) const; //produit scalaire
        Vector3D cross(const Vector3D& other) const; //produit vectorie

        float length() const;
        float squaredLength() const;
        Vector3D normalize() const;

        friend std::ostream& operator<<(std::ostream& os, const Vector3D& v);
};
