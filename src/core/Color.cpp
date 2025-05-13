/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Color
*/

#include "core/Color.hpp"
#include <algorithm>

Color::Color() : r(0), g(0), b(0) {}

Color::Color(uint8_t r, uint8_t g, uint8_t b) : r(r), g(g), b(b) {}

Color Color::operator+(const Color& other) const {
    Color result(r + other.r, g + other.g, b + other.b);
    result.clamp();
    return result;
}

Color Color::operator*(float scalar) const {
    Color result(
        static_cast<uint8_t>(r * scalar),
        static_cast<uint8_t>(g * scalar),
        static_cast<uint8_t>(b * scalar)
    );
    result.clamp();
    return result;
}

void Color::clamp() {
    r = std::min(static_cast<uint8_t>(255), r);
    g = std::min(static_cast<uint8_t>(255), g);
    b = std::min(static_cast<uint8_t>(255), b);
}
