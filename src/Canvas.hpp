#pragma once

#include "Color.hpp"

namespace kray {
    class Canvas {
        private:
        protected:
            int width, height;
        public:
            Canvas(int width, int height) : width(width), height(height) {}
            virtual void setPixel(int x, int y, Color c) = 0;
            constexpr float getAspectRatio()
            {
                return static_cast<float>(width) / static_cast<float>(height);
            }
            int getWidth()
            {
                return width;
            }
            int getHeight()
            {
                return height;
            }
    };
}
