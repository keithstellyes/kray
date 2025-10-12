#include <iostream>

#include "SDLCanvas.hpp"
#include "Ray.hpp"

using namespace::kray;

int main()
{
    int canvasPixels = 1000;
    SDLCanvas canvas(canvasPixels, canvasPixels);
    Color color(1.0, 0.0, 0.0);
    Shape sphere(ShapeType::Sphere, Mat4::scaling(1, .5, 1));
    float wallSize = 7;
    float pixelSize = wallSize / static_cast<float>(canvasPixels);
    float half = wallSize / 2.0;
    float wallZ = 10;
    Point rayOrigin(0, 0, -5);

    for(int y = 0; y < canvas.getHeight(); y++) {
        float worldY = half - pixelSize * y;
        for(int x = 0; x < canvas.getWidth(); x++) {
            float worldX = -half + pixelSize * x;
            Point pos(worldX, worldY, wallZ);
            Ray r(rayOrigin, (pos - rayOrigin).normalize());
            std::vector<Intersection> xs = r.intersect(sphere);
            if(hit(xs)) {
                canvas.setPixel(x, y, color);
            }
        }
    }

    canvas.present();
    std::cout << "done drawing" << std::endl;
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
