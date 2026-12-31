#pragma once

#include <SDL3/SDL.h>

#include "map_renderer.h"

typedef struct {
    SDL_Renderer* sdl_renderer;
    MapRenderer map_renderer;
} Renderer;

int renderer_init(Renderer* renderer, SDL_Window *window);
void renderer_draw(Renderer* renderer);
void renderer_destroy(Renderer* renderer);
