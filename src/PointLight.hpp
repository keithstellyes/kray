#pragma once

#include "tuples.hpp"
#include "Color.hpp"

namespace kray {
    class PointLight {
        public:
            Color intensity;
            Point position;
            constexpr PointLight(const Point &position, const Color &intensity)
                : intensity(Color(intensity)), position(Point(position))
            {}
    };
}
