/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** SceneParser
*/

#include <libconfig.h++>
#include "core/Scene.hpp"

class SceneParser {
public:
    static bool parse(const std::string& filename, Scene& scene);
private:
    static bool parseCamera(const libconfig::Config& cfg, Scene& scene);
    static bool parsePrimitives(const libconfig::Config& cfg, Scene& scene);
    static bool parseLights(const libconfig::Config& cfg, Scene& scene);
};