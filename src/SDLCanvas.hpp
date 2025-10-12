#pragma once
#include <SDL3/SDL.h>

#include "Canvas.hpp"

namespace kray {
    class SDLCanvas : public Canvas {
        private:
            SDL_Window *window;
            SDL_Renderer *renderer;
            void createRenderer(const char *title, int w, int h);
            void createRenderer(const char *title, int w, int h, SDL_WindowFlags flags);

        public:
            SDLCanvas(const char *title, int w, int h);
            SDLCanvas(int width, int height);
            virtual void setPixel(int x, int y, Color c);
            ~SDLCanvas();
            void clear();
            void present();
            void drawRect(const SDL_FRect& rect);
    };
}
