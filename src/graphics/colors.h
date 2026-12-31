#include <SDL3/SDL.h>

// General
#define COLOR_BLACK       ((SDL_Color){0, 0, 0, 255})
#define COLOR_WHITE       ((SDL_Color){255, 255, 255, 255})

// Background
#define COLOR_BACKGROUND  ((SDL_Color){20, 24, 32, 255})

// Map
#define COLOR_LAND        ((SDL_Color){65, 75, 85, 255})
#define COLOR_BORDER      ((SDL_Color){25, 30, 35, 255})
#define COLOR_SELECTED    ((SDL_Color){255, 190, 60, 255})
#define COLOR_HOVER       ((SDL_Color){100, 150, 200, 255})

// UI
#define COLOR_TEXT        ((SDL_Color){230, 230, 230, 255})
#define COLOR_PANEL       ((SDL_Color){30, 35, 45, 240})

// Convertion
static inline SDL_FColor to_fcolor(SDL_Color color) {
    return ((SDL_FColor){color.r/255.0f, color.g/255.0f, color.b/255.0f, color.a/255.0f});
}
