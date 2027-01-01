#include <stdlib.h>

#include "map_renderer.h"
#include "colors.h"

#include "world_map.h"

#define MAP_WIDTH 1200.0f
#define MAP_HEIGHT 600.0f

static SDL_FPoint convert_map_point(MapPoint point) {
    SDL_FPoint result;

    result.x = (point.x + 180.0f) / 360.0f * MAP_WIDTH;
    result.y = (90.0f - point.y) / 180.0f * MAP_HEIGHT;

    return result;
}

int map_renderer_init(MapRenderer* map_renderer, SDL_Renderer* sdl_renderer) {
    map_renderer->sdl_renderer = sdl_renderer;

    map_renderer->vertices = malloc(sizeof(SDL_Vertex) * world_point_count);

    if (!map_renderer->vertices)
        return 0;

    for (unsigned int i = 0; i < world_point_count; i++) {
        SDL_FPoint position = convert_map_point(world_points[i]);

        map_renderer->vertices[i].position = position;
        map_renderer->vertices[i].color = to_fcolor(COLOR_LAND);
        map_renderer->vertices[i].tex_coord = (SDL_FPoint){0, 0};
    }

    return 1;
}

void map_renderer_draw(MapRenderer* map_renderer) {
    if (!map_renderer->vertices)
        return;
        
    SDL_SetRenderDrawColor(map_renderer->sdl_renderer, COLOR_BACKGROUND.r, COLOR_BACKGROUND.g, COLOR_BACKGROUND.b, 255);
    SDL_RenderFillRect(map_renderer->sdl_renderer, &(SDL_FRect){0, 0, MAP_WIDTH, MAP_HEIGHT});

    for (unsigned int i = 0; i < world_country_count; i++) {
        const MapCountry *country = &world_countries[i];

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

    free(map_renderer);
    map_renderer = NULL;
}