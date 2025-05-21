#include "core/Scene.hpp"
#include "core/PPMWriter.hpp"
#include "core/Vector3D.hpp"
#include "core/Ray.hpp"
#include "parser/SceneParser.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <cmath>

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

    const int width = 500;
    const int height = 500;
    const float fov = 60.0f;
    const float aspectRatio = static_cast<float>(width) / height;

    std::vector<Color> pixels;
    pixels.reserve(width * height);

    auto camera = scene.getCamera();
    if (!camera) {
        std::cerr << "Error: no camera defined in the scene." << std::endl;
        return 84;
    }

    Vector3D cameraPos = camera->getPosition();
    std::cout << "Camera position: " << cameraPos.x << " " << cameraPos.y << " " << cameraPos.z << std::endl;


    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float px = (2 * (x + 0.5f) / width - 1) * tan(fov * 0.5f * M_PI / 180.0f) * aspectRatio;
            float py = (1 - 2 * (y + 0.5f) / height) * tan(fov * 0.5f * M_PI / 180.0f);
            Vector3D dir = Vector3D(px, py, -1).normalize();
            Ray ray(cameraPos, dir);
            pixels.push_back(scene.traceRay(ray));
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
