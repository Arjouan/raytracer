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
