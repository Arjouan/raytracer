/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Color
*/

#include "Color.hpp"
#include <algorithm>

Color::Color() : r(0), g(0), b(0) {}

Color::Color(float red, float green, float blue)
    : r(red), g(green), b(blue) {}

Color Color::operator+(const Color& other) const {
    return Color(r + other.r, g + other.g, b + other.b);
}

Color Color::operator*(float scalar) const {
    return Color(r * scalar, g * scalar, b * scalar);
}

Color Color::operator*(const Color& other) const {
    return Color(r * other.r, g * other.g, b * other.b);
}

bool Color::operator==(const Color& other) const {
    return r == other.r && g == other.g && b == other.b;
}

void Color::clamp() {
    r = std::clamp(r, 0.0f, 1.0f);
    g = std::clamp(g, 0.0f, 1.0f);
    b = std::clamp(b, 0.0f, 1.0f);
}

std::ostream& operator<<(std::ostream& os, const Color& color) {
    os << "(" << color.r << ", " << color.g << ", " << color.b << ")";
    return os;
}