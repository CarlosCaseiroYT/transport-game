#pragma once

#include <SDL3/SDL.h>

#include "camera.h"

typedef struct {
    SDL_Renderer *sdl_renderer;

    float world_width;
    float world_height;

    SDL_FPoint *positions;
    SDL_Vertex *vertices;
    unsigned int vertex_count;
} MapRenderer;

int map_renderer_init(MapRenderer* map_renderer, SDL_Renderer *renderer, float world_width, float world_height);
void map_renderer_draw(MapRenderer* map_renderer, Camera* camera);
void map_renderer_destroy(MapRenderer* map_renderer);