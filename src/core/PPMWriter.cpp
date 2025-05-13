/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** PPMWriter
*/

#include "core/PPMWriter.hpp"
#include <fstream>

void PPMWriter::write(const std::string& filename, const std::vector<Color>& pixels, int width, int height) {
    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    file << "P3\n" << width << " " << height << "\n255\n";
    for (const auto& color : pixels) {
        file << static_cast<int>(color.r) << " "
             << static_cast<int>(color.g) << " "
             << static_cast<int>(color.b) << "\n";
    }
    file.close();
}
