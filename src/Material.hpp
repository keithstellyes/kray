#pragma once
#include "Color.hpp"

namespace kray {
    class Material {
        public:
            Color color;
            float ambient, diffuse, specular, shininess;
            constexpr Material() : color(Color(1, 1, 1)), ambient(.1), diffuse(.9), specular(.9), shininess(200) {}

            constexpr Material(const Color &color, float ambient, float diffuse, float specular, float shininess) :
                color(color), ambient(ambient), diffuse(diffuse), specular(specular), shininess(shininess)
        {
            if(ambient < 0 || diffuse < 0 || specular < 0 || shininess < 0) {
                throw std::runtime_error("All material params must be >= 0");
            }
        }
    };

}
