#pragma once

#include <SDL3/SDL.h>

#include "camera.h"

#include "map_renderer.h"

typedef struct {
    SDL_Renderer* sdl_renderer;

    Camera camera;
    MapRenderer map_renderer;
} Renderer;

int renderer_init(Renderer* renderer, SDL_Window *window);
void renderer_draw(Renderer* renderer, float delta_time);
void renderer_destroy(Renderer* renderer);

void renderer_handle_event(Renderer* renderer, SDL_Event* event);