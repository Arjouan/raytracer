#include "core/Scene.hpp"
#include "core/PPMWriter.hpp"
#include "core/Vector3D.hpp"
#include "core/Ray.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "materials/FlatColor.hpp"
#include <iostream>
#include <memory>

int main()
{
    const int width = 800;
    const int height = 600;
    const float fov = 90.0f;
    const float aspectRatio = static_cast<float>(width) / height;

    // Création de la scène
    Scene scene;
    scene.setAmbientLight(0.5f);

    // Matériaux
    auto redMat = std::make_shared<FlatColor>(Color(255, 0, 0));
    auto blueMat = std::make_shared<FlatColor>(Color(80, 80, 255));

    // Sphère
    scene.addPrimitive(std::make_shared<Sphere>(
        Vector3D(0, 0, -100),
        30.0f,
        redMat.get()
    ));

    // Plan (sol)
    scene.addPrimitive(std::make_shared<Plane>(
        Vector3D(0, -30, 0),      // point sur le plan
        Vector3D(0, 1, 0),        // normale vers le haut
        blueMat.get()
    ));

    std::vector<Color> pixels;
    pixels.reserve(width * height);

    // Rendu pixel par pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float px = (2 * (x + 0.5f) / width - 1) * tan(fov * 0.5 * M_PI / 180.0f) * aspectRatio;
            float py = (1 - 2 * (y + 0.5f) / height) * tan(fov * 0.5 * M_PI / 180.0f);
            Vector3D dir = Vector3D(px, py, -1).normalize();
            Ray ray(Vector3D(0, 0, 0), dir);
            pixels.push_back(scene.traceRay(ray));
        }
    }

    // Écriture dans le fichier .ppm
    PPMWriter writer;
    writer.write("output.ppm", pixels, width, height);

    std::cout << "✅ Image générée : output.ppm" << std::endl;
    return 0;
}
