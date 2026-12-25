#include "parser/SceneParser.hpp"
#include "core/Scene.hpp"
#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "camera/Camera.hpp"
#include "materials/FlatColor.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "primitives/Cylinder.hpp"
#include "primitives/Cone.hpp"
#include "lights/DirectionalLight.hpp"

#include <libconfig.h++>
#include <unordered_map>
#include <iostream>
#include <memory>

bool SceneParser::parse(const std::string& filename, Scene& scene)
{
    libconfig::Config cfg;
    cfg.setAutoConvert(true); // accept "5" as well as "5.0"

    try {
        cfg.readFile(filename.c_str());
    } catch (const libconfig::FileIOException& e) {
        std::cerr << "[Error] Failed to read config file: " << e.what() << std::endl;
        return false;
    } catch (const libconfig::ParseException& e) {
        std::cerr << "[Error] Parse error in " << e.getFile() << ":" << e.getLine() << " - " << e.getError() << std::endl;
        return false;
    }

    // 1. Ambient light
    float ambient = 0.0f;
    if (cfg.exists("ambient")) {
        cfg.lookup("ambient").lookupValue("strength", ambient);
    } else if (cfg.exists("lights")) {
        cfg.lookup("lights").lookupValue("ambient", ambient);
    }
    scene.setAmbientLight(ambient);
    std::cout << "[Info] Ambient light: " << ambient << std::endl;
    
    // 3. Materials
    std::unordered_map<std::string, std::shared_ptr<FlatColor>> matMap;
    if (cfg.exists("materials")) {
        const auto& mats = cfg.lookup("materials");
        for (int i = 0; i < mats.getLength(); ++i) {
            const auto& mat = mats[i];
            std::string name = "default";
            mat.lookupValue("name", name);
            const auto& c = mat.lookup("objectColor");
            int r = 255, g = 255, b = 255;
            c.lookupValue("r", r);
            c.lookupValue("g", g);
            c.lookupValue("b", b);
            matMap[name] = std::make_shared<FlatColor>(Color(r / 255.0f, g / 255.0f, b / 255.0f));
            std::cout << "[Info] Loaded material '" << name << "' (" << r << "," << g << "," << b << ")" << std::endl;
        }
    }
    
    // 4. Objects
    if (cfg.exists("objects")) {
        const auto& objs = cfg.lookup("objects");
        for (int i = 0; i < objs.getLength(); ++i) {
            const auto& o = objs[i];
            std::string type, mat;
            o.lookupValue("type", type);
            o.lookupValue("material", mat);
            
            if (!matMap.count(mat)) {
                std::cerr << "[Warning] Unknown material '" << mat << "', skipping object." << std::endl;
                continue;
            }
            
            float x, y, z;
            const auto& origin = o.lookup("origin");
            origin.lookupValue("x", x);
            origin.lookupValue("y", y);
            origin.lookupValue("z", z);
            auto material = matMap[mat];
            
            if (type == "sphere") {
                float radius;
                o.lookup("properties").lookupValue("radius", radius);
                scene.addPrimitive(std::make_shared<Sphere>(Vector3D(x, y, z), radius, material));
                std::cout << "[Info] Added sphere at (" << x << "," << y << "," << z << "), r=" << radius << std::endl;
            } else if (type == "plane") {
                const auto& n = o.lookup("properties").lookup("normal");
                float nx, ny, nz;
                n.lookupValue("x", nx);
                n.lookupValue("y", ny);
                n.lookupValue("z", nz);
                scene.addPrimitive(std::make_shared<Plane>(Vector3D(x, y, z), Vector3D(nx, ny, nz), material));
                std::cout << "[Info] Added plane at (" << x << "," << y << "," << z << "), normal=(" << nx << "," << ny << "," << nz << ")" << std::endl;
            } else if (type == "cylinder") {
                float radius, height;
                o.lookup("properties").lookupValue("radius", radius);
                o.lookup("properties").lookupValue("height", height);
                scene.addPrimitive(std::make_shared<Cylinder>(Vector3D(x, y, z), radius, height, material));
                std::cout << "[Info] Added cylinder at (" << x << "," << y << "," << z << "), radius=" << radius << ", height=" << height << std::endl;
            } else if (type == "cone") {
                float radius, height;
                o.lookup("properties").lookupValue("radius", radius);
                o.lookup("properties").lookupValue("height", height);
                scene.addPrimitive(std::make_shared<Cone>(Vector3D(x, y, z), radius, height, material));
                std::cout << "[Info] Added cone at (" << x << "," << y << "," << z << "), radius=" << radius << ", height=" << height << std::endl;
            } else {
                std::cerr << "[Warning] Unknown object type: " << type << std::endl;
            }
        }
    }
    
    // 5. Lights
    if (cfg.exists("lights") && cfg.lookup("lights").exists("directional")) {
        const auto& lights = cfg.lookup("lights").lookup("directional");
        for (int i = 0; i < lights.getLength(); ++i) {
            const auto& l = lights[i];
            float x, y, z;
            l.lookupValue("x", x);
            l.lookupValue("y", y);
            l.lookupValue("z", z);
            scene.addLight(std::make_shared<DirectionalLight>(Vector3D(x, y, z), 1.0f, Color(1, 1, 1)));
            std::cout << "[Info] Added directional light (" << x << "," << y << "," << z << ")" << std::endl;
        }
    } else {
        std::cout << "[Info] No directional lights found. Using default light." << std::endl;
        scene.addLight(std::make_shared<DirectionalLight>(Vector3D(-1, -1, -1), 1.0f, Color(1, 1, 1)));
    }
    
    // 6. Camera
    const libconfig::Setting* cams = nullptr;
    if (cfg.exists("cameras")) {
        cams = &cfg.lookup("cameras");
    } else if (cfg.exists("camera") && cfg.lookup("camera").isList()) {
        cams = &cfg.lookup("camera");
    }

    if (cams && cams->isList() && cams->getLength() > 0) {
        const auto& cam = (*cams)[0];
        float x = 0, y = 0, z = 0, lx = 0, ly = 0, lz = -1, fov = 60.0f;
        int w = 500, h = 500;

        if (cam.exists("position")) {
            const auto& position = cam.lookup("position");
            position.lookupValue("x", x);
            position.lookupValue("y", y);
            position.lookupValue("z", z);
        }
        if (cam.exists("lookAt")) {
            const auto& lookAt = cam.lookup("lookAt");
            lookAt.lookupValue("x", lx);
            lookAt.lookupValue("y", ly);
            lookAt.lookupValue("z", lz);
        }
        cam.lookupValue("fieldOfView", fov);

        if (!cam.exists("size") || !cam.lookup("size").lookupValue("width", w)
            || !cam.lookup("size").lookupValue("height", h)) {
            std::cerr << "[Error] Missing camera resolution (width/height)." << std::endl;
            return false;
        }
        if (w <= 0 || h <= 0 || fov <= 0 || fov >= 180) {
            std::cerr << "[Error] Invalid camera resolution or field of view." << std::endl;
            return false;
        }
        if (x == lx && y == ly && z == lz) {
            std::cerr << "[Error] The camera position and lookAt must be different." << std::endl;
            return false;
        }

        scene.setCamera(std::make_shared<Camera>(
            Vector3D(x, y, z),
            Vector3D(lx, ly, lz),
            fov,
            w,
            h
        ));
        std::cout << "[Info] Camera loaded at (" << x << ", " << y << ", " << z
                << "), lookAt (" << lx << ", " << ly << ", " << lz
                << "), FOV " << fov << std::endl;

    } else {
        std::cerr << "[Error] No valid camera found in scene file." << std::endl;
        return false;
    }

    return true;
}
