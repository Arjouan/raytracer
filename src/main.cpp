#include "core/Scene.hpp"
#include "primitives/Sphere.hpp"
#include "materials/FlatColor.hpp"
#include "core/PPMWriter.hpp"
#include <iostream>
#include <memory>

int main()
{
    const int width = 800;
    const int height = 600;
    const float fov = 90.0f;
    const float aspectRatio = static_cast<float>(width) / height;

    Scene scene;
    scene.setAmbientLight(0.5f);

    // Matériau rouge
    auto redMaterial = std::make_shared<FlatColor>(Color(255, 0, 0));

    // Sphère au centre
    scene.addPrimitive(std::make_shared<Sphere>(Vector3D(0, 0, -100), 30.0f, redMaterial.get()));

    std::vector<Color> pixels;
    pixels.reserve(width * height);

    // Lancer les rayons pixel par pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float px = (2 * (x + 0.5f) / width - 1) * tan(fov * 0.5 * M_PI / 180.0f) * aspectRatio;
            float py = (1 - 2 * (y + 0.5f) / height) * tan(fov * 0.5 * M_PI / 180.0f);
            Vector3D direction = Vector3D(px, py, -1).normalize();
            Ray ray(Vector3D(0, 0, 0), direction);
            Color color = scene.traceRay(ray);
            pixels.push_back(color);
        }
    }

    // Écriture de l'image dans output.ppm
    PPMWriter writer;
    writer.write("output.ppm", pixels, width, height);

    std::cout << "Image générée : output.ppm" << std::endl;
    return 0;
}
