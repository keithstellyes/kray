#pragma once

#include "tuples.hpp"
#include "Mat.hpp"
#include "Material.hpp"

namespace kray {
    enum ShapeType {
        Empty,
        Sphere
    };
    std::ostream& operator <<(std::ostream &os, const ShapeType &s)
    {
        switch(s) {
            case ShapeType::Empty:
                os << "(Empty Shape)";
                break;
            case ShapeType::Sphere:
                os << "Sphere";
                break;
        }
        return os;
    }

    class Shape {
        private:
            constexpr Vec3 normalAtSphere(const Point &p) const
            {
                Point objectPoint = this->transform.invert() * p;
                Vec3 objectNormal = objectPoint - Point(0, 0, 0);
                Vec3 worldNormal = this->transform.invert().transpose() * objectNormal;
                return worldNormal.normalize();
            }
        public:
            ShapeType shapeType;
            Mat4 transform;
            Material material;
            constexpr Shape() : shapeType(ShapeType::Empty), material(Material()) {}

            constexpr Shape(ShapeType shapeType)
            {
                this->shapeType = shapeType;
                this->transform = Mat4::identity();
                this->material = Material();
            }
            constexpr Shape(ShapeType shapeType, const Mat4 &transform)
            {
                this->shapeType = shapeType;
                this->transform = transform;
            }
            constexpr Shape(ShapeType shapeType, const Mat4 &transform, const Material &material)
            {
                this->shapeType = shapeType;
                this->transform = transform;
                this->material = material;
            }

            friend constexpr bool operator ==(const Shape &lhs, const Shape &rhs)
            {
                return lhs.shapeType == rhs.shapeType;
            }
            friend std::ostream& operator <<(std::ostream& os, const Shape &s)
            {
                os << s.shapeType;
                return os;
            }


            constexpr Vec3 normalAt(const Point &p) const
            {
                switch(this->shapeType) {
                    case ShapeType::Sphere:
                        return this->normalAtSphere(p);
                    case ShapeType::Empty:
                        throw std::runtime_error("Tried to get the normal on an empty shape");
                }
                throw std::runtime_error("unexpectated shape type");
                return Vec3(NAN, NAN, NAN);
            }
    };
}
