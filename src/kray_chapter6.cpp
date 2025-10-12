#include <iostream>

#include "Light.hpp"
#include "PointLight.hpp"
#include "SDLCanvas.hpp"
#include "Ray.hpp"

using namespace::kray;

int main()
{
    int canvasPixels = 500;
    SDLCanvas canvas(canvasPixels, canvasPixels);
    Material material;
    material.color = Color(1, .2, 1);
    Shape sphere(ShapeType::Sphere, Mat4::identity(), material);
    PointLight light(Point(-10, 10, -10), Color(1, 1, 1));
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
            std::optional<Intersection> xopt = hit(xs);;
            if(xopt.has_value()) {
                Intersection ix = xopt.value();
                Point point = r.position(ix.t);
                Vec3 normal = ix.s.normalAt(point);
                Vec3 eye = -r.direction;
                Color color = doLight(ix.s.material, light, point, eye, normal);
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
