#pragma once

#include <cmath>
#include "PointLight.hpp"
#include "Material.hpp"

namespace kray {
    const Color doLight(const Material &m, const PointLight &light,
            const Point &position, const Vec3 &eye, const Vec3 &normal)
    {
        Color effectiveColor = m.color * light.intensity;
        Vec3 lightv = (light.position - position).normalize();
        Color ambient = effectiveColor * m.ambient;
        float lightDotNormal = lightv.dot(normal);
        Color diffuse;
        Color specular;
        if(lightDotNormal < 0) {
            diffuse = Colors::BLACK;
            specular = Colors::BLACK;
        } else {
            diffuse = effectiveColor * m.diffuse * lightDotNormal;
            Vec3 reflect = (-lightv).reflect(normal);
            float reflectDotEye = reflect.dot(eye);
            if(reflectDotEye < 0) {
                specular = Colors::BLACK;
            } else {
                float factor = std::pow(reflectDotEye, m.shininess);
                specular = light.intensity * m.specular * factor;
            }
        }

        return ambient + diffuse + specular;
    }
}
