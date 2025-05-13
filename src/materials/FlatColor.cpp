/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** FlatColor
*/

#include "materials/FlatColor.hpp"

FlatColor::FlatColor(const Color& color) : _color(color) {}

Color FlatColor::shade(float ambientIntensity) const {
    return _color * ambientIntensity;
}
