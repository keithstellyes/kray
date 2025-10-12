#pragma once

#include <algorithm>
namespace kray {
    class Color {
        public:
            float r, g, b;
            constexpr Color()
            {
                r = 0;
                g = 0;
                b = 0;
            }
            constexpr Color(float r, float g, float b)
            {
                this->r = r;
                this->g = g;
                this->b = b;
            }

            constexpr friend Color operator +(const Color& lhs, const Color& rhs)
            {
                return Color(lhs.r + rhs.r, lhs.g + rhs.g, lhs.b + rhs.b);
            }
            constexpr friend bool operator ==(const Color& lhs, const Color& rhs)
            {
                return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b && rhs.b;
            }
            constexpr friend Color operator -(const Color& lhs, const Color& rhs)
            {
                return Color(lhs.r - rhs.r, lhs.g - rhs.g, lhs.b - rhs.b);
            }
            constexpr friend Color operator *(const Color& lhs, const float rhs)
            {
                return Color(lhs.r * rhs, lhs.g * rhs, lhs.b * rhs);
            }
            constexpr friend Color operator *(const float lhs, const Color& rhs)
            {
                return rhs * lhs;
            }
            constexpr friend Color operator *(const Color& lhs, const Color& rhs)
            {
                return Color(lhs.r * rhs.r, lhs.g * rhs.g, lhs.b * rhs.b);
            }
            constexpr Color clamp()
            {
                return Color(std::clamp(r, 0.0f, 1.0f),
                        std::clamp(g, 0.0f, 1.0f),
                        std::clamp(b, 0.0f, 1.0f));
            }
    };
    class Colors {
        public:
            constexpr static Color BLACK = Color(0, 0, 0);
    };
}
