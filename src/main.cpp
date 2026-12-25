#include "core/Scene.hpp"
#include "core/PPMWriter.hpp"
#include "core/Vector3D.hpp"
#include "core/Ray.hpp"
#include "parser/SceneParser.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main(int ac, char **av)
{
    if (ac != 2) {
        std::cerr << "Usage: ./raytracer <scene.cfg>\n";
        std::cerr << "       ./raytracer -help\n";
        return 84;
    }

    if (std::string(av[1]) == "-help") {
        std::cout << "Usage: ./raytracer <scene.cfg>\n";
        std::cout << "Example: ./raytracer scenes/example.cfg\n";
        return 0;
    }

    Scene scene;
    if (!SceneParser::parse(av[1], scene)) {
        std::cerr << "Error: could not parse the scene file." << std::endl;
        return 84;
    }

    auto camera = scene.getCamera();
    if (!camera) {
        std::cerr << "Error: no camera defined in the scene." << std::endl;
        return 84;
    }

    const int width = camera->getWidth();
    const int height = camera->getHeight();

    std::vector<Color> pixels;
    pixels.reserve(static_cast<size_t>(width) * height);

    Vector3D cameraPos = camera->getPosition();
    std::cout << "Camera position: " << cameraPos.x << " " << cameraPos.y << " " << cameraPos.z << std::endl;


    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float u = (x + 0.5f) / width;
            float v = 1.0f - (y + 0.5f) / height;
            pixels.push_back(scene.traceRay(camera->generateRay(u, v)));
        }
    }

    PPMWriter writer;
    std::cout << "Writing output to output.ppm..." << std::endl;
    writer.write("output.ppm", pixels, width, height);
    std::cout << "Done!" << std::endl;
    std::cout << "Rendering completed successfully." << std::endl;
    std::cout << "Output saved to output.ppm" << std::endl;

    return 0;
}
