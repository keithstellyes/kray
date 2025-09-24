#include <iostream>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>

#include "tuples.hpp"
#include "SDLCanvas.hpp"

using namespace::kray;

void drawGrid(Canvas &canvas)
{
    for(int i = 0; i < 500; i++) {
        for(int j = 0; j < 500; j++) {
            Color c(1, 1, 1);
            if(i % 20 == 0 || j % 20 == 0) {
                c = Color(0, 0, 0);
            }
            canvas.setPixel(i, j, c);
        }
    }
}

int main()
{
    SDLCanvas canvas(500, 500);

    uint64_t lastTicks = SDL_GetTicks();
    Environment env;
    // per ms
    env.gravity = Vec3(0, 1/1000.0/1000.0, 0.0);
    Projectile proj(Point(0.0, 0.0, 0.0), Vec3(20.0/1000.0, 0.0, 0.0));

    while(1) {
        SDL_Event e;
        SDL_WaitEventTimeout(&e, 20);

        uint64_t now = SDL_GetTicks();
        uint64_t elapsed = 0;
        if(now >= lastTicks) {
            elapsed = now - lastTicks;
            lastTicks = now;
        }
        //canvas.clear();
        drawGrid(canvas);

        for(uint64_t i = 0; i < elapsed; i++) {
            proj.tick(env);
        }
        Point pos = proj.position;
        SDL_FRect rect = {.x = pos.x - 20.0f,
            .y = pos.y - 20.0f,
            .w = 40, .h = 40};
        std::cout << pos.x << ',' << pos.y << '\n';
        canvas.drawRect(rect);
        canvas.present();

        if(e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)) {
            std::cout << "Got quit event. Exiting gracefully." << std::endl;
            break;
        }
    }
    return 0;
}
