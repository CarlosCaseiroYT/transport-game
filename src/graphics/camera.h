#pragma once

#include <SDL3/SDL.h>

typedef struct {
    SDL_Renderer* sdl_renderer;

    float x;
    float y;

    float zoom;
    float target_zoom;
    float min_zoom;
    float max_zoom;
    SDL_FPoint zoom_anchor;
    float zoom_anchor_screen_x;
    float zoom_anchor_screen_y;
    
    int viewport_width;
    int viewport_height;

    float world_width;
    float world_height;

    bool dragging;

    float drag_start_x;
    float drag_start_y;

} Camera;

void camera_init(Camera* camera, SDL_Renderer* sdl_renderer, float world_width, float world_height);
void camera_update(Camera* camera, float delta_time);
void camera_destroy(Camera* camera);

SDL_FPoint world_to_screen(Camera *camera, SDL_FPoint world);
SDL_FPoint screen_to_world(Camera *camera, SDL_FPoint screen);

void camera_update_viewport(Camera *camera);
void camera_clamp(Camera *camera);
void camera_zoom(Camera *camera, float mouse_x, float mouse_y, float amount);

void camera_start_drag(Camera* camera, float mouse_x, float mouse_y);
void camera_drag(Camera* camera, float mouse_x, float mouse_y);
void camera_end_drag(Camera* camera);