/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Color
*/


#pragma once

#include <iostream>

class Color {
public:
    float r;
    float g;
    float b;

    Color();
    Color(float red, float green, float blue);

    Color operator+(const Color& other) const;
    Color operator*(float scalar) const;
    Color operator*(const Color& other) const; // composante par composante
    bool operator==(const Color& other) const;

    void clamp(); // optionnel : force les composantes entre 0 et 1
};

// Pour l'affichage avec std::cout
std::ostream& operator<<(std::ostream& os, const Color& color);