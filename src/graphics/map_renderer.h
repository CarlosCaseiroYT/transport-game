#pragma once

#include <SDL3/SDL.h>

typedef struct {
    SDL_Renderer *sdl_renderer;
    SDL_Vertex *vertices;
    unsigned int vertex_count;
} MapRenderer;

int map_renderer_init(MapRenderer* map_renderer, SDL_Renderer *renderer);
void map_renderer_draw(MapRenderer* map_renderer);
void map_renderer_destroy(MapRenderer* map_renderer);