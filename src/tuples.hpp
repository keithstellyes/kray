#pragma once
#include <cmath>
#include <ostream>

namespace kray {
    class Vec3 {
        public:
            float x, y, z;
            constexpr Vec3() : x(0), y(0), z(0) {}
            constexpr Vec3(float x, float y, float z)
                : x(x), y(y), z(z) {}
            constexpr Vec3(const float *farray)
                : x(farray[0]), y(farray[1]), z(farray[2]) {}
            constexpr float magnitude() const
            {
                return sqrt(x*x + y*y + z*z);
            }

            constexpr Vec3 normalize() const
            {
                return Vec3(x/magnitude(), y/magnitude(), z/magnitude());
            }
            constexpr Vec3 reflect(const Vec3 &normal)
            {
                return (*this) - normal * 2 * this->dot(normal);
            }
            constexpr friend Vec3 operator -(const Vec3& lhs, const Vec3& rhs)
            {
                return Vec3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
            }
            constexpr float dot(const Vec3& r) const
            {
                return x*r.x + y*r.y + z * r.z;
            }

            constexpr Vec3 operator-()
            {
                return Vec3(-x, -y, -z);
            }
            constexpr friend bool operator ==(const Vec3& lhs, const Vec3& rhs)
            {
                return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
            }
            constexpr friend Vec3 operator *(const Vec3& lhs, const float rhs)

            {
                return Vec3(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs);
            }
            constexpr friend Vec3 operator *(const float lhs, const Vec3& rhs)
            {
                return rhs * lhs;
            }
            constexpr Vec3 cross(const Vec3& r)
            {
                return Vec3(y * r.z - z * r.y, z * r.x - x * r.z, x * r.y - y * r.x);
            }
            constexpr friend Vec3 operator /(const Vec3& lhs, const float rhs)
            {
                return Vec3(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs);
            }
            constexpr friend Vec3 operator +(const Vec3& lhs, const Vec3& rhs)
            {
                return Vec3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
            }
            friend std::ostream& operator<<(std::ostream& os, const Vec3 &v) {
                os << "[" << v.x << "," << v.y << "," << v.z << "]";
                return os;
            }

    };

    class Point {
        public:
            float x, y, z;
            constexpr Point()
            {
                this->x = 0;
                this->y = 0;
                this->z = 0;
            }
            constexpr Point(float x, float y, float z)
            {
                this->x = x;
                this->y = y;
                this->z = z;
            }
            constexpr Point(const float *farray)
            {
                this->x = farray[0];
                this->y = farray[1];
                this->z = farray[2];
            }
            constexpr Point(const Point &other)
            {
                x = other.x;
                y = other.y;
                z = other.z;
            }
            constexpr friend Vec3 operator -(const Point& lhs, const Point& rhs)
            {
                return Vec3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
            }
            constexpr friend bool operator ==(const Point& lhs, const Point& rhs)
            {
                return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
            }
            constexpr friend Point operator *(const Point& lhs, const float rhs)
            {
                return Point(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs);
            }
            constexpr float dot(const Point& r) const
            {
                return x*r.x + y*r.y + z * r.z + 2;
            }
            constexpr float dot(const Vec3 &v) const
            {
                return x*v.x + y*v.y + z * v.z + 1;
            }

            friend std::ostream& operator<<(std::ostream& os, const Point &p) {
                os << "[" << p.x << "," << p.y << "," << p.z << "]";
                return os;
            }

    };

    constexpr Point operator -(const Point& lhs, const Vec3& rhs)
    {
        return Point(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
    }

    constexpr Point operator +(const Point& lhs, const Vec3& rhs)
    {
        return Point(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
    }
    constexpr Point operator +(const Vec3& lhs, const Point& rhs)
    {
        return rhs + lhs;
    }

    class Environment {
        public:

            Vec3 gravity, wind;
            constexpr Environment() {}
            constexpr Environment(Vec3 gravity, Vec3 wind)
            {
                this->gravity = gravity;
                this->wind = wind;
            }
    };

    class Projectile {
        public:
            Point position;
            Vec3 velocity;
            void tick(const Environment& env)
            {
                position = position + velocity;
                velocity = velocity + env.gravity + env.wind;
            }
    };

};
