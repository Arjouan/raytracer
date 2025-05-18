#include "parser/SceneParser.hpp"
#include "core/Scene.hpp"
#include "core/Vector3D.hpp"
#include "core/Color.hpp"
#include "camera/Camera.hpp"
#include "materials/FlatColor.hpp"
#include "primitives/Sphere.hpp"
#include "primitives/Plane.hpp"
#include "primitives/Cylinder.hpp"
#include "lights/DirectionalLight.hpp"
#include <libconfig.h++>
#include <iostream>
#include <unordered_map>
#include <memory>
#include "primitives/Cone.hpp"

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

    // --- 1. Ambient ---
    if (cfg.exists("ambient")) {
        const libconfig::Setting& amb = cfg.lookup("ambient");
        float strength = 0.0f;
        amb.lookupValue("strength", strength);
        scene.setAmbientLight(strength);
    } else if (cfg.exists("lights")) {
        const libconfig::Setting& lights = cfg.lookup("lights");
        float ambient = 0.0f;
        lights.lookupValue("ambient", ambient);
        scene.setAmbientLight(ambient);
    }

    // --- 2. Camera ---
    // New style: camera = (...) or cameras = (...)
    const libconfig::Setting* cams = nullptr;
    if (cfg.exists("cameras")) {
        cams = &cfg.lookup("cameras");
    } else if (cfg.exists("camera") && cfg.lookup("camera").isList()) {
        cams = &cfg.lookup("camera");
    }
    if (cams && cams->isList() && cams->getLength() > 0) {
        const libconfig::Setting& cam = (*cams)[0];
        float x, y, z, lx, ly, lz, fov;
        int width, height;
        cam.lookupValue("position.x", x);
        cam.lookupValue("position.y", y);
        cam.lookupValue("position.z", z);
        cam.lookupValue("direction.x", lx);
        cam.lookupValue("direction.y", ly);
        cam.lookupValue("direction.z", lz);
        cam.lookupValue("fieldOfView", fov);
        const libconfig::Setting& size = cam.lookup("size");
        size.lookupValue("width", width);
        size.lookupValue("height", height);
        float aspect = static_cast<float>(width) / height;
        scene.setCamera(std::make_shared<Camera>(
            Vector3D(x, y, z), Vector3D(lx, ly, lz), fov, aspect
        ));
    }
    // Old style: camera : { ... }
    else if (cfg.exists("camera") && cfg.lookup("camera").isGroup()) {
        const libconfig::Setting& cam = cfg.lookup("camera");
        float x, y, z, lx, ly, lz, fov;
        int width, height;
        cam.lookupValue("position.x", x);
        cam.lookupValue("position.y", y);
        cam.lookupValue("position.z", z);
        cam.lookupValue("lookAt.x", lx);
        cam.lookupValue("lookAt.y", ly);
        cam.lookupValue("lookAt.z", lz);
        cam.lookupValue("fieldOfView", fov);
        const libconfig::Setting& res = cam.lookup("resolution");
        res.lookupValue("width", width);
        res.lookupValue("height", height);
        float aspect = static_cast<float>(width) / height;
        scene.setCamera(std::make_shared<Camera>(
            Vector3D(x, y, z), Vector3D(lx, ly, lz), fov, aspect
        ));
    }

    // --- 3. Materials (new style only) ---
    std::unordered_map<std::string, std::shared_ptr<FlatColor>> materialMap;
    if (cfg.exists("materials")) {
        const libconfig::Setting& mats = cfg.lookup("materials");
        for (int i = 0; i < mats.getLength(); ++i) {
            const libconfig::Setting& mat = mats[i];
            std::string name = "default";
            if (mat.exists("name"))
                mat.lookupValue("name", name);
            const libconfig::Setting& color = mat.lookup("objectColor");
            int r = 255, g = 255, b = 255;
            color.lookupValue("r", r);
            color.lookupValue("g", g);
            color.lookupValue("b", b);
            materialMap[name] = std::make_shared<FlatColor>(Color(r, g, b));
        }
    }

    // --- 4. Primitives/Objects ---
    // New style: objects = (...)
    if (cfg.exists("objects")) {
        const libconfig::Setting& objs = cfg.lookup("objects");
        for (int i = 0; i < objs.getLength(); ++i) {
            const libconfig::Setting& obj = objs[i];
            std::string type = "sphere", matName = "default";
            obj.lookupValue("type", type);
            obj.lookupValue("material", matName);
            const libconfig::Setting& origin = obj.lookup("origin");
            float x, y, z;
            origin.lookupValue("x", x);
            origin.lookupValue("y", y);
            origin.lookupValue("z", z);
            auto matIt = materialMap.find(matName);

            if (type == "sphere") {
                const libconfig::Setting& props = obj.lookup("properties");
                float radius;
                props.lookupValue("radius", radius);
                if (matIt != materialMap.end()) {
                    scene.addPrimitive(std::make_shared<Sphere>(
                        Vector3D(x, y, z), radius, matIt->second.get()
                    ));
                }
            } else if (type == "plane") {
                const libconfig::Setting& props = obj.lookup("properties");
                const libconfig::Setting& normal = props.lookup("normal");
                float nx, ny, nz;
                normal.lookupValue("x", nx);
                normal.lookupValue("y", ny);
                normal.lookupValue("z", nz);
                if (matIt != materialMap.end()) {
                    scene.addPrimitive(std::make_shared<Plane>(
                        Vector3D(x, y, z), Vector3D(nx, ny, nz), matIt->second.get()
                    ));
                }
            } else if (type == "cylinder") {
                const libconfig::Setting& props = obj.lookup("properties");
                float radius, height;
                props.lookupValue("radius", radius);
                props.lookupValue("height", height);
                if (matIt != materialMap.end()) {
                    scene.addPrimitive(std::make_shared<Cylinder>(
                        Vector3D(x, y, z), radius, height, matIt->second.get()
                    ));
                }
            } else if (type == "cone") {
                const libconfig::Setting& props = obj.lookup("properties");
                float radius, height;
                props.lookupValue("radius", radius);
                props.lookupValue("height", height);
                if (matIt != materialMap.end()) {
                    scene.addPrimitive(std::make_shared<Cone>(
                        Vector3D(x, y, z), radius, height, matIt->second.get()
                    ));
                }
        }
    }
}
    // Old style: primitives : { spheres = (...), planes = (...) }
    else if (cfg.exists("primitives")) {
        const libconfig::Setting& prims = cfg.lookup("primitives");
        if (prims.exists("spheres")) {
            const libconfig::Setting& spheres = prims.lookup("spheres");
            for (int i = 0; i < spheres.getLength(); ++i) {
                const libconfig::Setting& sph = spheres[i];
                float x, y, z, r;
                int cr, cg, cb;
                sph.lookupValue("x", x);
                sph.lookupValue("y", y);
                sph.lookupValue("z", z);
                sph.lookupValue("r", r);
                const libconfig::Setting& color = sph.lookup("color");
                color.lookupValue("r", cr);
                color.lookupValue("g", cg);
                color.lookupValue("b", cb);
                scene.addPrimitive(std::make_shared<Sphere>(
                    Vector3D(x, y, z), r, new FlatColor(Color(cr, cg, cb))
                ));
            }
        }
        if (prims.exists("planes")) {
            const libconfig::Setting& planes = prims.lookup("planes");
            for (int i = 0; i < planes.getLength(); ++i) {
                const libconfig::Setting& pl = planes[i];
                std::string axis;
                float pos;
                int cr, cg, cb;
                pl.lookupValue("axis", axis);
                pl.lookupValue("position", pos);
                const libconfig::Setting& color = pl.lookup("color");
                color.lookupValue("r", cr);
                color.lookupValue("g", cg);
                color.lookupValue("b", cb);
                Vector3D normal(0, 0, 0);
                if (axis == "X") normal = Vector3D(1, 0, 0);
                else if (axis == "Y") normal = Vector3D(0, 1, 0);
                else if (axis == "Z") normal = Vector3D(0, 0, 1);
                Vector3D point = normal * pos;
                scene.addPrimitive(std::make_shared<Plane>(
                    point, normal, new FlatColor(Color(cr, cg, cb))
                ));
            }
        }
    }

    // --- 5. Lights ---
    if (cfg.exists("lights")) {
        const libconfig::Setting& lights = cfg.lookup("lights");
        if (lights.exists("directional")) {
            const libconfig::Setting& dirs = lights.lookup("directional");
            for (int i = 0; i < dirs.getLength(); ++i) {
                const libconfig::Setting& dir = dirs[i];
                float x, y, z;
                dir.lookupValue("x", x);
                dir.lookupValue("y", y);
                dir.lookupValue("z", z);
                scene.addLight(std::make_shared<DirectionalLight>(
                    Vector3D(x, y, z), 1.0f, Color(255, 255, 255)
                ));
            }
        }
    } else {
        // Always add a default light if none found
        scene.addLight(std::make_shared<DirectionalLight>(
            Vector3D(0, 0, -1), 1.0f, Color(255, 255, 255)
        ));
    }

    return true;
}
