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
