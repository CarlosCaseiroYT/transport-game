#include <stdlib.h>

#include "camera.h"

void camera_update_min_zoom(Camera* camera) {
    float zoom_x = camera->viewport_width / camera->world_width;
    float zoom_y = camera->viewport_height / camera->world_height;

    camera->min_zoom = SDL_max(zoom_x, zoom_y);
}

void camera_init(Camera* camera, SDL_Renderer* sdl_renderer, float world_width, float world_height) {
    camera->sdl_renderer = sdl_renderer;
    
    camera->x = 0;
    camera->y = 0;

    camera->zoom = 1;
    camera->target_zoom = 1;

    camera->world_width = world_width;
    camera->world_height = world_height;

    camera_update_viewport(camera);
    camera->max_zoom = 20;
    
    camera->zoom = SDL_clamp(camera->zoom, camera->min_zoom, camera->max_zoom);
    camera->target_zoom = camera->zoom;
}

void camera_destroy(Camera* camera) {
    return;
}

void camera_update(Camera* camera, float delta_time) {
    float zoom_speed = 50.0f;

    float t = 1.0f - SDL_expf(-zoom_speed * delta_time);

    float previous_zoom = camera->zoom;
    camera->zoom += (camera->target_zoom - camera->zoom) * t;

    if (SDL_fabsf(camera->target_zoom - camera->zoom) < 0.0001f) {
        camera->zoom = camera->target_zoom;
    }

    if (camera->zoom != previous_zoom) {
        camera->x = camera->zoom_anchor.x - (camera->zoom_anchor_screen_x - camera->viewport_width / 2.0f) / camera->zoom;
        camera->y = camera->zoom_anchor.y - (camera->zoom_anchor_screen_y - camera->viewport_height / 2.0f) / camera->zoom;
    }

    camera_clamp(camera);
}

SDL_FPoint world_to_screen(Camera *camera, SDL_FPoint world) {
    SDL_FPoint screen;
    screen.x = (world.x - camera->x) * camera->zoom + camera->viewport_width / 2.0f;
    screen.y = (world.y - camera->y) * camera->zoom + camera->viewport_height / 2.0f;
    return screen;
}

SDL_FPoint screen_to_world(Camera *camera, SDL_FPoint screen) {
    SDL_FPoint world;
    world.x = (screen.x - camera->viewport_width / 2.0f) / camera->zoom + camera->x;
    world.y = (screen.y - camera->viewport_height / 2.0f) / camera->zoom + camera->y;
    return world;
}

void camera_update_viewport(Camera* camera) {
    SDL_GetRenderOutputSize(camera->sdl_renderer, &camera->viewport_width, &camera->viewport_height);
    camera_update_min_zoom(camera);
    camera->zoom = SDL_clamp(camera->zoom, camera->min_zoom, camera->max_zoom);
    camera->target_zoom = camera->zoom;
    camera_clamp(camera);
}

void camera_clamp(Camera *camera) {
    float half_width = camera->viewport_width / (2.0f * camera->zoom);
    float half_height = camera->viewport_height / (2.0f * camera->zoom);

    float min_x = half_width;
    float max_x = camera->world_width - half_width;

    float min_y = half_height;
    float max_y = camera->world_height - half_height;

    if (min_x > max_x) {
        camera->x = camera->world_width / 2.0f;
    } else {
        camera->x = SDL_clamp(camera->x, min_x, max_x);
    }

    if (min_y > max_y) {
        camera->y = camera->world_height / 2.0f;
    } else {
        camera->y = SDL_clamp(camera->y, min_y, max_y);
    }
}

void camera_zoom(Camera *camera, float mouse_x, float mouse_y, float amount) {
    camera->zoom_anchor = screen_to_world(camera, (SDL_FPoint){ mouse_x, mouse_y });
    camera->target_zoom *= amount;
    camera->target_zoom = SDL_clamp(camera->target_zoom, camera->min_zoom, camera->max_zoom);

    camera->zoom_anchor_screen_x = mouse_x;
    camera->zoom_anchor_screen_y = mouse_y;
}

void camera_start_drag(Camera* camera, float mouse_x, float mouse_y) {
    camera->dragging = true;

    camera->drag_start_x = mouse_x;
    camera->drag_start_y = mouse_y;
}

void camera_drag(Camera* camera, float mouse_x, float mouse_y) {
    if (!camera->dragging)
        return;

    float dx = mouse_x - camera->drag_start_x;
    float dy = mouse_y - camera->drag_start_y;

    camera->x -= dx / camera->zoom;
    camera->y -= dy / camera->zoom;

    camera->drag_start_x = mouse_x;
    camera->drag_start_y = mouse_y;

    camera_clamp(camera);
}

void camera_end_drag(Camera* camera) {
    camera->dragging = false;
}
