#include "renderer.h"

int renderer_init(Renderer* renderer, SDL_Window *window) {
    SDL_Renderer *sdl_renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    renderer->sdl_renderer = sdl_renderer;

    map_renderer_init(&renderer->map_renderer, renderer->sdl_renderer);

    return 1;
}

void renderer_draw(Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer->sdl_renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer->sdl_renderer);

    map_renderer_draw(&renderer->map_renderer);

    SDL_RenderPresent(renderer->sdl_renderer);
}

void renderer_destroy(Renderer* renderer) {
    map_renderer_destroy(&renderer->map_renderer);

    SDL_DestroyRenderer(renderer->sdl_renderer);
}