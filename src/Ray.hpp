#pragma once

#include <algorithm>
#include <vector>
#include <optional>

#include "tuples.hpp"
#include "Mat.hpp"
#include "Shape.hpp"
#include "World.hpp"

namespace kray {
    class Intersection {
        public:
            float t;
            Shape s;
            Intersection(float t, Shape s)
            {
                this->t = t;
                this->s = s;
            }
            Intersection(Shape s, float t)
            {
                this->s = s;
                this->t = t;
            }
            constexpr friend bool operator ==(const Intersection &lhs, const Intersection &rhs)
            {
                return lhs.t == rhs.t && lhs.s == rhs.s;
            }
            friend std::ostream& operator<<(std::ostream& os, const Intersection &i) {
                os << i.t << ',' << i.s;
                return os;
            }

    };
    std::optional<Intersection> hit(std::vector<Intersection> xs)
    {
        std::optional<Intersection> result;
        for(Intersection i : xs) {
            if(i.t >= 0) {
                if(!result || (result.value().t) < i.t) {
                    result = i;
                }
            }
        }
        return result;
    }
    class Ray {
        public:
            Point origin;
            Vec3 direction;
            Ray() {}
            constexpr Ray(const Point &origin, const Vec3 &direction)
            {
                this->origin = Point(origin);
                this->direction = Vec3(direction);
            }

            friend std::ostream& operator<<(std::ostream& os, const Ray &r) {
                os << "origin: " << r.origin << ";" << r.direction;
                return os;
            }

            Point position(float t)
            {
                return origin + direction * t;
            }

            constexpr std::vector<Intersection> intersectSphere(const Shape &shape) const
            {
                Ray r2 = (*this) * shape.transform.invert();
                Vec3 sphereToRay = r2.origin - Point(0, 0, 0);
                float a = r2.direction.dot(r2.direction);
                float b = 2 * r2.direction.dot(sphereToRay);
                float c = sphereToRay.dot(sphereToRay) - 1;
                float disc = b * b - 4 * a * c;
                if(disc < 0) {
                    return std::vector<Intersection>();
                }
                float sqrtdisc = sqrt(disc);
                std::vector<Intersection> v;
                v.push_back(Intersection((-b - sqrtdisc) / (2 * a), shape));
                v.push_back(Intersection((-b + sqrtdisc) / (2 * a), shape));
                return v;
            }

            constexpr std::vector<Intersection> intersect(const Shape &shape) const
            {
                switch(shape.shapeType) {
                    case ShapeType::Sphere:
                        return intersectSphere(shape);
                        break;
                    default:
                        return std::vector<Intersection>();
                }
            }

            constexpr std::vector<Intersection> intersect(const World &world) const
            {
                std::vector<Intersection> v;
                for(auto it = world.cbegin(); it < world.cend(); it++)
                {
                    const Shape s = *it;
                    std::vector<Intersection> subv = intersect(s);
                    v.insert(v.end(), subv.begin(), subv.end());
                }
                std::sort(v.begin(), v.end(),
                        [](const Intersection &a, const Intersection &b) {
                            return a.t < b.t;
                        });
                return v;
            }

            constexpr friend Ray operator *(const Ray &lhs, const Mat4 &rhs)
            {
                return Ray(rhs * lhs.origin, rhs * lhs.direction);
            }

            constexpr friend bool operator ==(const Ray &lhs, const Ray &rhs)
            {
                return lhs.origin == rhs.origin && lhs.direction == rhs.direction;
            }
    };
}
