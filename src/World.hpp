#pragma once

#include "PointLight.hpp"
#include "Shape.hpp"

namespace kray {
    class World {
        private:
            std::vector<Shape> shapes;
        public:
            PointLight light;
            constexpr World() : light(PointLight(Point(-10, 10, -10), Color(1, 1, 1))) {}
            constexpr std::vector<Shape>::iterator begin()
            {
                return shapes.begin();
            }
            constexpr std::vector<Shape>::iterator end()
            {
                return shapes.end();
            }
            constexpr std::vector<Shape>::const_iterator cbegin() const
            {
                return shapes.cbegin();
            }
            constexpr std::vector<Shape>::const_iterator cend() const
            {
                return shapes.cbegin();
            }
            constexpr void addShape(const Shape &s)
            {
                shapes.push_back(s);
            }
    };
}
