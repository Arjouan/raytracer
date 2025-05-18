/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-sakhr.lameiti
** File description:
** SceneParser
*/

#include "parser/SceneParser.hpp"
#include "core/Scene.hpp"
#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "camera/Camera.hpp"
#include "materials/FlatColor.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "lights/DirectionalLight.hpp"
#include <iostream>
#include <memory>
#include <vector>

bool SceneParser::parse(const std::string& filename, Scene& scene)
{
    libconfig::Config cfg;
    try {
        cfg.readFile(filename.c_str());
    } catch (const libconfig::FileIOException& e) {
        std::cerr << "Error reading file: " << e.what() << std::endl;
        return false;
    } catch (const libconfig::ParseException& e) {
        std::cerr << "Parse error: " << e.getError() << " at line " << e.getLine() << std::endl;
        return false;
    }

    if (!parseCamera(cfg, scene)) return false;
    if (!parsePrimitives(cfg, scene)) return false;
    if (!parseLights(cfg, scene)) return false;
    return true;
}

bool SceneParser::parseCamera(const libconfig::Config& cfg, Scene& scene)
{
    if (!cfg.exists("camera")) {
        std::cerr << "Missing 'camera' section." << std::endl;
        return false;
    }

    const libconfig::Setting& cam = cfg.lookup("camera");

    Vector3D position, lookAt;
    double fov = 60.0;
    int width = 800, height = 600;

    if (!cam.exists("position")) {
        std::cerr << "❌ Missing 'position' in camera section." << std::endl;
        return false;
    }

    if (!cam.exists("lookAt")) {
        std::cerr << "❌ Missing 'lookAt' in camera section." << std::endl;
        return false;
    }

    if (!cam.exists("resolution")) {
        std::cerr << "❌ Missing 'resolution' in camera section." << std::endl;
        return false;
    }

    cam.lookupValue("position.x", position.x);
    cam.lookupValue("position.y", position.y);
    cam.lookupValue("position.z", position.z);

    cam.lookupValue("lookAt.x", lookAt.x);
    cam.lookupValue("lookAt.y", lookAt.y);
    cam.lookupValue("lookAt.z", lookAt.z);

    cam.lookupValue("fieldOfView", fov);

    const libconfig::Setting& res = cam.lookup("resolution");
    res.lookupValue("width", width);
    res.lookupValue("height", height);

    float aspectRatio = static_cast<float>(width) / height;
    auto camera = std::make_shared<Camera>(position, lookAt, fov, aspectRatio);
    scene.setCamera(camera);

    return true;
}

bool SceneParser::parsePrimitives(const libconfig::Config& cfg, Scene& scene)
{
    if (!cfg.exists("primitives")) {
        std::cerr << "Missing 'primitives' section." << std::endl;
        return false;
    }
    const libconfig::Setting& primitives = cfg.lookup("primitives");
    static std::vector<std::shared_ptr<FlatColor>> materials;

    // Spheres
    if (primitives.exists("spheres")) {
        const libconfig::Setting& spheres = primitives["spheres"];
        for (int i = 0; i < spheres.getLength(); ++i) {
            const libconfig::Setting& s = spheres[i];
            float x, y, z, r;
            int cr, cg, cb;
            s.lookupValue("x", x);
            s.lookupValue("y", y);
            s.lookupValue("z", z);
            s.lookupValue("r", r);

            const libconfig::Setting& color = s["color"];
            color.lookupValue("r", cr);
            color.lookupValue("g", cg);
            color.lookupValue("b", cb);

            auto material = std::make_shared<FlatColor>(Color(cr, cg, cb));
            materials.push_back(material); // keep alive
            scene.addPrimitive(std::make_shared<Sphere>(Vector3D(x, y, z), r, material.get()));
        }
    }

    // Planes
    if (primitives.exists("planes")) {
        const libconfig::Setting& planes = primitives["planes"];
        for (int i = 0; i < planes.getLength(); ++i) {
            const libconfig::Setting& p = planes[i];
            std::string axis;
            float position;
            int cr, cg, cb;

            p.lookupValue("axis", axis);
            p.lookupValue("position", position);

            const libconfig::Setting& color = p["color"];
            color.lookupValue("r", cr);
            color.lookupValue("g", cg);
            color.lookupValue("b", cb);

            auto material = std::make_shared<FlatColor>(Color(cr, cg, cb));
            materials.push_back(material); // keep alive

            Vector3D normal;
            if (axis == "X") normal = Vector3D(1, 0, 0);
            else if (axis == "Y") normal = Vector3D(0, 1, 0);
            else if (axis == "Z") normal = Vector3D(0, 0, 1);
            else {
                std::cerr << "❌ Unknown axis: " << axis << std::endl;
                return false;
            }

            Vector3D point = normal * position;
            scene.addPrimitive(std::make_shared<Plane>(point, normal, material.get()));
        }
    }

    return true;
}

bool SceneParser::parseLights(const libconfig::Config& cfg, Scene& scene)
{
    if (!cfg.exists("lights")) {
        std::cerr << "Missing 'lights' section." << std::endl;
        return false;
    }

    const libconfig::Setting& lights = cfg.lookup("lights");

    // Ambient light
    float ambientIntensity = 0.0f;
    if (lights.lookupValue("ambient", ambientIntensity)) {
        scene.setAmbientLight(ambientIntensity);
    }

    // Directional lights
    if (lights.exists("directional")) {
        const libconfig::Setting& dirLights = lights["directional"];
        for (int i = 0; i < dirLights.getLength(); ++i) {
            const libconfig::Setting& d = dirLights[i];
            float x, y, z;
            d.lookupValue("x", x);
            d.lookupValue("y", y);
            d.lookupValue("z", z);

            scene.addLight(std::make_shared<DirectionalLight>(Vector3D(x, y, z), 1.0f, Color(255, 255, 255)));
        }
    }

    return true;
}
