/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** PPMWriter
*/

#pragma once

#include "core/Color.hpp"
#include <vector>
#include <string>

class PPMWriter {
public:
    void write(const std::string& filename, const std::vector<Color>& pixels, int width, int height);
};
