#include <cstdint>
#include <cmath>
#include <stdexcept>

#include "SDLCanvas.hpp"

using namespace::kray;

SDLCanvas::SDLCanvas(const char *title, int width, int height) : Canvas(width, height)
{
    this->createRenderer(title, width, height);
}

SDLCanvas::SDLCanvas(int width, int height) : Canvas(width, height)
{
    this->createRenderer("SDLCanvas", width, height);
}

void SDLCanvas::createRenderer(const char *title, int w, int h)
{
    this->createRenderer(title, w, h, 0);
}

void SDLCanvas::createRenderer(const char *title, int w, int h, SDL_WindowFlags flags)
{
    this->window = SDL_CreateWindow(title, w, h, flags);
    if(!this->window) {
        throw std::runtime_error("Failed to create SDL windo!");
    }
    this->renderer = SDL_CreateRenderer(this->window, NULL);
    if(!this->renderer) {
        throw std::runtime_error("Failed to create SDL renderer!");
    }
}

SDLCanvas::~SDLCanvas()
{
    SDL_DestroyRenderer(this->renderer);
    SDL_DestroyWindow(this->window);
}

void SDLCanvas::setPixel(int x, int y, Color c)
{
    c = c.clamp();
    uint8_t r, g, b;
    r = static_cast<uint8_t>(std::round(c.r * 255));
    g = static_cast<uint8_t>(std::round(c.g * 255));
    b = static_cast<uint8_t>(std::round(c.b * 255));

    SDL_SetRenderDrawColor(this->renderer, r, g, b, SDL_ALPHA_OPAQUE);
    SDL_RenderPoint(this->renderer, x, y);
}

void SDLCanvas::present()
{
    SDL_RenderPresent(this->renderer);
}

void SDLCanvas::clear()
{
    SDL_SetRenderDrawColor(this->renderer, 255, 255, 255, 255);
    SDL_RenderClear(this->renderer);
}

void SDLCanvas::drawRect(const SDL_FRect& rect)
{
    SDL_SetRenderDrawColor(this->renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(this->renderer, &rect);
}

