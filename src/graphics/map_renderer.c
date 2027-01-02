#include <stdlib.h>

#include "map_renderer.h"
#include "colors.h"

#include "world_map.h"

static SDL_FPoint convert_map_point(MapRenderer* map_renderer, MapPoint point) {
    SDL_FPoint result;

    result.x = (point.x + 180.0f) / 360.0f * map_renderer->world_width;
    result.y = (90.0f - point.y) / 180.0f * map_renderer->world_height;

    return result;
}

int map_renderer_init(MapRenderer* map_renderer, SDL_Renderer* sdl_renderer, float world_width, float world_height) {
    map_renderer->sdl_renderer = sdl_renderer;

    map_renderer->world_width = world_width;
    map_renderer->world_height = world_height;

    map_renderer->vertices = malloc(sizeof(SDL_Vertex) * world_point_count);
    map_renderer->positions = malloc(sizeof(SDL_FPoint) * world_point_count);

    if (!map_renderer->vertices || !map_renderer->positions)
        return 0;

    for (unsigned int i = 0; i < world_point_count; i++) {
        SDL_FPoint position = convert_map_point(map_renderer, world_points[i]);
        map_renderer->positions[i] = position;

        map_renderer->vertices[i].color = to_fcolor(COLOR_LAND);
        map_renderer->vertices[i].tex_coord = (SDL_FPoint){0, 0};
    }

    return 1;
}

void map_renderer_draw(MapRenderer* map_renderer, Camera* camera) {
    if (!map_renderer->vertices)
        return;
        
    SDL_SetRenderDrawColor(map_renderer->sdl_renderer, COLOR_BACKGROUND.r, COLOR_BACKGROUND.g, COLOR_BACKGROUND.b, 255);

    SDL_FPoint top_left = world_to_screen(camera, (SDL_FPoint){0, 0});
    SDL_FPoint bottom_right = world_to_screen(camera, (SDL_FPoint){ map_renderer->world_width, map_renderer->world_height });
    SDL_FRect background = { .x = top_left.x, .y = top_left.y, .w = bottom_right.x - top_left.x, .h = bottom_right.y - top_left.y };

    SDL_RenderFillRect(map_renderer->sdl_renderer, &background);

    for (unsigned int i = 0; i < world_point_count; i++) {
        map_renderer->vertices[i].position = world_to_screen(camera, map_renderer->positions[i]);
    }

    for (unsigned int i = 0; i < world_country_count; i++) {
        const MapCountry *country = &world_countries[i];

        if (SDL_strcmp(country->iso, "ATA") == 0)
            continue;

        SDL_RenderGeometry(
            map_renderer->sdl_renderer,
            NULL,
            map_renderer->vertices,
            (int)world_point_count,
            &world_indices[country->first_index],
            (int)country->index_count
        );
    }
}

void map_renderer_destroy(MapRenderer* map_renderer) {
    free(map_renderer->vertices);
    map_renderer->vertices = NULL;

    free(map_renderer->positions);
    map_renderer->positions = NULL;
    
    free(map_renderer);
    map_renderer = NULL;
}