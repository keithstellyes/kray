#include <iostream>
#include "tuples.hpp"
#include "Mat.hpp"
#include "SDLCanvas.hpp"
#include <numbers>

using namespace::kray;

void drawPoint(SDLCanvas &canvas, const Point &p)
{
    // left x = -1.0
    // top y = -1.0
    float canvasX = static_cast<float>(canvas.getWidth()) * ((p.x + 1.0) / 2.0);
    float canvasY = static_cast<float>(canvas.getHeight()) * ((p.y + 1.0) / 2.0);
    SDL_FRect r = {.x = canvasX - 5, .y = canvasY - 5, .w = 10, .h = 10};
    canvas.drawRect(r);
}

int main()
{
    float PI = std::numbers::pi;
    SDLCanvas canvas(1000, 1000);
    for(int i = 0; i < 12; i++) {
        float twelfth = (2 * PI) / 12.0;
        drawPoint(canvas,  Mat4::rotZ(twelfth * i) * Point(0, -.9, 0));
    }
    canvas.present();


    while(1) {
        SDL_Event e;
        SDL_WaitEvent(&e);

        if(e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)) {
            std::cout << "Quitting" << std::endl;
            break;
        }
    }

    return 0;
}
