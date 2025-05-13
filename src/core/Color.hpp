/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** Color
*/

#pragma once

#include <cstdint>

class Color {
public:
    uint8_t r, g, b;  // Valeurs de rouge, vert et bleu (0-255)

    Color();
    Color(uint8_t r, uint8_t g, uint8_t b);
    
    Color operator+(const Color& other) const;  // Addition de couleurs
    Color operator*(float scalar) const;  // Multiplication par un scalaire
    
    void clamp();  // Limite les valeurs entre 0 et 255
};