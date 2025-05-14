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

    Vector3D position, rotation;
    double fov = 60.0;
    int width = 800, height = 600;

    cam.lookupValue("position.x", position.x);
    cam.lookupValue("position.y", position.y);
    cam.lookupValue("position.z", position.z);

    cam.lookupValue("rotation.x", rotation.x);
    cam.lookupValue("rotation.y", rotation.y);
    cam.lookupValue("rotation.z", rotation.z);

    cam.lookupValue("fieldOfView", fov);

    const libconfig::Setting& res = cam.lookup("resolution");
    res.lookupValue("width", width);
    res.lookupValue("height", height);

    Camera camera(position, rotation, fov, width, height);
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

    // Parse spheres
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
            scene.addPrimitive(std::make_shared<Sphere>(Vector3D(x, y, z), r, material));
        }
    }

    // Parse planes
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
            scene.addPrimitive(std::make_shared<Plane>(axis, position, material));
        }
    }

    return true;
}
