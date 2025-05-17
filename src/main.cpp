#include "core/Scene.hpp"
#include "core/PPMWriter.hpp"
#include "core/Vector3D.hpp"
#include "core/Ray.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "materials/FlatColor.hpp"
#include "lights/DirectionalLight.hpp"
#include "parser/SceneParser.hpp"

#include <iostream>
#include <memory>

int main(int ac, char **av)
{
    const int width = 500;
    const int height = 500;
    const float fov = 60.0f;
    const float aspectRatio = static_cast<float>(width) / height;

    Scene scene;

    // ✅ Si un fichier est passé en argument, on parse
    if (ac == 2) {
        if (!SceneParser::parse(av[1], scene)) {
            std::cerr << "❌ Failed to parse scene from file." << std::endl;
            return 84;
        } else {
            std::cout << "✅ Scene parsed from file: " << av[1] << std::endl;
        }
    } else {
        std::cout << "ℹ️ No scene file provided, using hardcoded scene." << std::endl;

        scene.setAmbientLight(0.2f); // lumière ambiante faible

        // Matériaux
        auto red = std::make_shared<FlatColor>(Color(255, 0, 0));
        auto gray = std::make_shared<FlatColor>(Color(150, 150, 150));

        // Sphère rouge
        scene.addPrimitive(std::make_shared<Sphere>(
            Vector3D(0, 10, -100),
            30.0f,
            red.get()
        ));

        // Sol
        scene.addPrimitive(std::make_shared<Plane>(
            Vector3D(0, -30, 0),
            Vector3D(0, 1, 0),
            gray.get()
        ));

        // Lumière directionnelle
        auto sun = std::make_shared<DirectionalLight>(
            Vector3D(-0.8f, -0.6f, -1).normalize(),
            1.2f,
            Color(255, 255, 255)
        );
        scene.addLight(sun);

        //Camera
        scene.setCamera(std::make_shared<Camera>(
            Vector3D(0, 0, 0),         // position
            Vector3D(0, 0, -1),        // lookAt
            fov,
            aspectRatio
        ));
    }

    // Rendu pixel par pixel
    std::vector<Color> pixels;
    pixels.reserve(width * height);
    auto camera = scene.getCamera();
    if (!camera) {
        std::cerr << "❌ No camera set in the scene!" << std::endl;
        return 84;
    }
    Vector3D cameraPos = scene.getCamera()->getPosition();

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float px = (2 * (x + 0.5f) / width - 1) * tan(fov * 0.5 * M_PI / 180.0f) * aspectRatio;
            float py = (1 - 2 * (y + 0.5f) / height) * tan(fov * 0.5 * M_PI / 180.0f);
            Vector3D dir = Vector3D(px, py, -1).normalize();
            Ray ray(cameraPos, dir);
            pixels.push_back(scene.traceRay(ray));
        }
    }

    // Export PPM
    PPMWriter writer;
    writer.write("output.ppm", pixels, width, height);
    std::cout << "✅ Image générée : output.ppm" << std::endl;

    return 0;
}
