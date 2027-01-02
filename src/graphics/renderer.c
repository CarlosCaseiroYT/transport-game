#include "renderer.h"

#define WORLD_WIDTH 1200
#define WORLD_HEIGHT 600

int renderer_init(Renderer* renderer, SDL_Window *window) {
    SDL_Renderer *sdl_renderer = SDL_CreateRenderer(window, NULL);
    renderer->sdl_renderer = sdl_renderer;

    camera_init(&renderer->camera, renderer->sdl_renderer, WORLD_WIDTH, WORLD_HEIGHT);

    map_renderer_init(&renderer->map_renderer, renderer->sdl_renderer, WORLD_WIDTH, WORLD_HEIGHT);

    return 1;
}

void renderer_draw(Renderer* renderer, float delta_time) {
    SDL_SetRenderDrawColor(renderer->sdl_renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer->sdl_renderer);

    camera_update(&renderer->camera, delta_time);
    map_renderer_draw(&renderer->map_renderer, &renderer->camera);

    SDL_RenderPresent(renderer->sdl_renderer);
}

void renderer_destroy(Renderer* renderer) {
    camera_destroy(&renderer->camera);
    
    map_renderer_destroy(&renderer->map_renderer);

    SDL_DestroyRenderer(renderer->sdl_renderer);
}

void renderer_handle_event(Renderer* renderer, SDL_Event* event) {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);

    switch (event->type) {
        case SDL_EVENT_WINDOW_RESIZED:
            camera_update_viewport(&renderer->camera);
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            float zoom_factor = SDL_powf(1.03f, event->wheel.y);
            // float zoom_factor = event->wheel.y > 0 ? 1.02f : 0.98f;
            camera_zoom(&renderer->camera, mouse_x, mouse_y, zoom_factor);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                camera_start_drag(&renderer->camera, event->button.x, event->button.y);
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event->button.button == SDL_BUTTON_LEFT) {
                camera_end_drag(&renderer->camera);
            }
            break;
        case SDL_EVENT_MOUSE_MOTION:
            camera_drag(&renderer->camera, event->motion.x, event->motion.y);
            break;
    }
}