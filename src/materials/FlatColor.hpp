/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** FlatColor
*/

#pragma once

#include "materials/IMaterial.hpp"

class FlatColor : public IMaterial {
public:
    FlatColor(const Color& color);
    Color shade(float ambientIntensity) const override;

private:
    Color _color;
};
