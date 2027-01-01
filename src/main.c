#include <SDL3/SDL.h>
#include <stdbool.h>

#include "renderer.h"

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Erro SDL: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Transport Game",
        1280,
        720,
        SDL_WINDOW_RESIZABLE
    );

    Renderer renderer;
    renderer_init(&renderer, window);

    if (!window) {
        SDL_Log("Erro ao criar janela: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_WINDOW_RESIZED:
                    renderer_handle_event(&renderer, &event);
                    break;
            }
        }

        renderer_draw(&renderer);
    }

    renderer_destroy(&renderer);

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
