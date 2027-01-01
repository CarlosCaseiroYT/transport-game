#include <stdlib.h>

#include "camera.h"

void camera_init(Camera* camera, SDL_Renderer* sdl_renderer, float world_width, float world_height) {
    camera->sdl_renderer = sdl_renderer;
    
    camera->x = 0;
    camera->y = 0;

    camera->zoom = 1;

    camera->viewport_width = 0;
    camera->viewport_height = 0;

    camera->world_width = world_width;
    camera->world_height = world_height;
}

void camera_destroy(Camera* camera) {
    return;
}

SDL_FPoint world_to_screen(Camera *camera, SDL_FPoint world) {
    SDL_FPoint screen;
    screen.x = (world.x - camera->x) * camera->zoom + camera->viewport_width / 2.0f;
    screen.y = (world.y - camera->y) * camera->zoom + camera->viewport_height / 2.0f;
    return screen;
}

SDL_FPoint screen_to_world(Camera *camera, SDL_FPoint screen) {
    SDL_FPoint world;
    world.x = (screen.x - camera->viewport_width / 2.0f) / camera->zoom + camera->x;
    world.y = (screen.y - camera->viewport_height / 2.0f) / camera->zoom + camera->y;
    return world;
}

void camera_update_viewport(Camera* camera) {
    SDL_GetRenderOutputSize(camera->sdl_renderer, &camera->viewport_width, &camera->viewport_height);
}

void camera_clamp(Camera *camera) {
    float half_width = camera->viewport_width / (2.0f * camera->zoom);
    float half_height = camera->viewport_height / (2.0f * camera->zoom);

    float min_x = half_width;
    float max_x = camera->world_width - half_width;

    float min_y = half_height;
    float max_y = camera->world_height - half_height;

    if (min_x > max_x) {
        camera->x = camera->world_width / 2.0f;
    } else {
        camera->x = SDL_clamp(camera->x, min_x, max_x);
    }

    if (min_y > max_y) {
        camera->y = camera->world_height / 2.0f;
    } else {
        camera->y = SDL_clamp(camera->y, min_y, max_y);
    }
}
