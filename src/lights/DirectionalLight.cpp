#include "lights/DirectionalLight.hpp"
#include "core/Ray.hpp"
#include "core/Scene.hpp"

DirectionalLight::DirectionalLight(const Vector3D& direction, float intensity, const Color& color)
    : _direction(direction.normalize()), _intensity(intensity), _color(color) {}

Color DirectionalLight::computeLighting(const Vector3D& point, const Vector3D& normal, const Scene& scene) const {
    // Ombres : lancer un rayon vers la lumière (direction opposée)
    Ray shadowRay(point + normal * 0.001f, -_direction);

    for (const auto& prim : scene.getPrimitives()) {
        auto hit = prim->intersect(shadowRay);
        if (hit) {
            return Color(0, 0, 0); // ombré
        }
    }

    float dot = std::max(0.f, normal.dot(_direction));
    return _color * (_intensity * dot);
}
