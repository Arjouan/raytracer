/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** FlatColorMaterial
*/

#pragma once

#include "materials/IMaterial.hpp"
#include "core/Color.hpp"

class FlatColorMaterial : public IMaterial {
public:
    FlatColorMaterial(const Color& color) : _color(color) {}
    Color shade(float intensity) const override {
        return _color * intensity;
    }

private:
    Color _color;
};
