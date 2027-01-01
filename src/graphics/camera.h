#pragma once

#include <SDL3/SDL.h>

typedef struct {
    SDL_Renderer* sdl_renderer;

    float x;
    float y;
    float zoom;
    int viewport_width;
    int viewport_height;

    float world_width;
    float world_height;
} Camera;

void camera_init(Camera* camera, SDL_Renderer* sdl_renderer, float world_width, float world_height);
void camera_destroy(Camera* camera);

SDL_FPoint world_to_screen(Camera *camera, SDL_FPoint world);
SDL_FPoint screen_to_world(Camera *camera, SDL_FPoint screen);

void camera_update_viewport(Camera *camera);
void camera_clamp(Camera *camera);
