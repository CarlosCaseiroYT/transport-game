#include <SDL3/SDL.h>

/* Base */
#define COLOR_BASE0       ((SDL_Color){234, 231, 225, 255}) // #eae7e1
#define COLOR_BASE1       ((SDL_Color){231, 226, 218, 255}) // #e7e2da
#define COLOR_BASE2       ((SDL_Color){225, 218, 208, 255}) // #e1dad0

/* Surface */
#define COLOR_SURFACE0    ((SDL_Color){214, 204, 193, 255}) // #d6ccc1
#define COLOR_SURFACE1    ((SDL_Color){204, 190, 176, 255}) // #ccbeb0
#define COLOR_SURFACE2    ((SDL_Color){197, 177, 160, 255}) // #c5b1a0

/* Overlay */
#define COLOR_OVERLAY0    ((SDL_Color){198, 171, 159, 255}) // #c6ab9f
#define COLOR_OVERLAY1    ((SDL_Color){188, 153, 142, 255}) // #bc998e
#define COLOR_OVERLAY2    ((SDL_Color){181, 139, 125, 255}) // #b58b7d

/* Text */
#define COLOR_TEXT0       ((SDL_Color){36, 46, 66, 255})    // #242e42
#define COLOR_TEXT1       ((SDL_Color){43, 56, 85, 255})    // #2b3855
#define COLOR_TEXT2       ((SDL_Color){50, 65, 103, 255})   // #324167

/* Red */
#define COLOR_RED0        ((SDL_Color){130, 38, 63, 255})   // #82263f
#define COLOR_RED1        ((SDL_Color){151, 37, 38, 255})   // #972526
#define COLOR_RED2        ((SDL_Color){172, 55, 37, 255})   // #ac3725
#define COLOR_RED3        ((SDL_Color){193, 62, 34, 255})   // #c13e22
#define COLOR_RED4        ((SDL_Color){218, 80, 32, 255})   // #da5020
#define COLOR_RED5        ((SDL_Color){228, 113, 42, 255})  // #e4712a
#define COLOR_RED6        ((SDL_Color){236, 173, 55, 255})  // #ecad37

/* Orange */
#define COLOR_ORANGE0     ((SDL_Color){130, 58, 38, 255})   // #823a26
#define COLOR_ORANGE1     ((SDL_Color){151, 76, 38, 255})   // #974c26
#define COLOR_ORANGE2     ((SDL_Color){172, 91, 37, 255})   // #ac5b25
#define COLOR_ORANGE3     ((SDL_Color){193, 103, 34, 255})  // #c16722
#define COLOR_ORANGE4     ((SDL_Color){216, 115, 32, 255})  // #d87320
#define COLOR_ORANGE5     ((SDL_Color){229, 135, 41, 255})  // #e58729
#define COLOR_ORANGE6     ((SDL_Color){236, 173, 55, 255})  // #ecad37

/* Yellow */
#define COLOR_YELLOW0     ((SDL_Color){130, 58, 38, 255})   // #823a26
#define COLOR_YELLOW1     ((SDL_Color){149, 94, 38, 255})   // #955e26
#define COLOR_YELLOW2     ((SDL_Color){172, 118, 37, 255})  // #ac7625
#define COLOR_YELLOW3     ((SDL_Color){193, 140, 34, 255})  // #c18c22
#define COLOR_YELLOW4     ((SDL_Color){217, 155, 32, 255})  // #d99b20
#define COLOR_YELLOW5     ((SDL_Color){226, 164, 44, 255})  // #e2a42c
#define COLOR_YELLOW6     ((SDL_Color){236, 173, 55, 255})  // #ecad37

/* Green */
#define COLOR_GREEN0      ((SDL_Color){38, 130, 103, 255})  // #268267
#define COLOR_GREEN1      ((SDL_Color){38, 150, 87, 255})   // #269657
#define COLOR_GREEN2      ((SDL_Color){37, 172, 78, 255})   // #25ac4e
#define COLOR_GREEN3      ((SDL_Color){34, 193, 71, 255})   // #22c147
#define COLOR_GREEN4      ((SDL_Color){33, 217, 62, 255})   // #21d93e
#define COLOR_GREEN5      ((SDL_Color){41, 229, 42, 255})   // #29e52a
#define COLOR_GREEN6      ((SDL_Color){100, 237, 54, 255})  // #64ed36

/* Teal */
#define COLOR_TEAL0       ((SDL_Color){38, 66, 130, 255})   // #264282
#define COLOR_TEAL1       ((SDL_Color){38, 99, 151, 255})   // #266397
#define COLOR_TEAL2       ((SDL_Color){37, 137, 172, 255})  // #2589ac
#define COLOR_TEAL3       ((SDL_Color){34, 166, 193, 255})  // #22a6c1
#define COLOR_TEAL4       ((SDL_Color){33, 203, 217, 255})  // #21cbd9
#define COLOR_TEAL5       ((SDL_Color){42, 229, 217, 255})  // #2ae5d9
#define COLOR_TEAL6       ((SDL_Color){55, 236, 192, 255})  // #37ecc0

/* Blue */
#define COLOR_BLUE0       ((SDL_Color){38, 66, 130, 255})   // #264282
#define COLOR_BLUE1       ((SDL_Color){37, 87, 151, 255})   // #255797
#define COLOR_BLUE2       ((SDL_Color){37, 107, 172, 255})  // #256bac
#define COLOR_BLUE3       ((SDL_Color){34, 124, 193, 255})  // #227cc1
#define COLOR_BLUE4       ((SDL_Color){33, 147, 217, 255})  // #2193d9
#define COLOR_BLUE5       ((SDL_Color){42, 172, 229, 255})  // #2aace5
#define COLOR_BLUE6       ((SDL_Color){55, 198, 236, 255})  // #37c6ec

/* Sapphire */
#define COLOR_SAPPHIRE0   ((SDL_Color){38, 66, 130, 255})   // #264282
#define COLOR_SAPPHIRE1   ((SDL_Color){37, 71, 151, 255})   // #254797
#define COLOR_SAPPHIRE2   ((SDL_Color){37, 78, 172, 255})   // #254eac
#define COLOR_SAPPHIRE3   ((SDL_Color){34, 82, 193, 255})   // #2252c1
#define COLOR_SAPPHIRE4   ((SDL_Color){33, 102, 217, 255})  // #2166d9
#define COLOR_SAPPHIRE5   ((SDL_Color){42, 143, 229, 255})  // #2a8fe5
#define COLOR_SAPPHIRE6   ((SDL_Color){55, 198, 236, 255})  // #37c6ec

/* Purple */
#define COLOR_PURPLE0     ((SDL_Color){47, 40, 128, 255})   // #2f2880
#define COLOR_PURPLE1     ((SDL_Color){66, 37, 152, 255})   // #422598
#define COLOR_PURPLE2     ((SDL_Color){91, 36, 173, 255})   // #5b24ad
#define COLOR_PURPLE3     ((SDL_Color){109, 34, 195, 255})  // #6d22c3
#define COLOR_PURPLE4     ((SDL_Color){130, 33, 217, 255})  // #8221d9
#define COLOR_PURPLE5     ((SDL_Color){170, 43, 227, 255})  // #aa2be3
#define COLOR_PURPLE6     ((SDL_Color){221, 55, 236, 255})  // #dd37ec

/* Magenta */
#define COLOR_MAGENTA0    ((SDL_Color){99, 42, 127, 255})   // #632a7f
#define COLOR_MAGENTA1    ((SDL_Color){145, 37, 151, 255})  // #912597
#define COLOR_MAGENTA2    ((SDL_Color){172, 37, 153, 255})  // #ac2599
#define COLOR_MAGENTA3    ((SDL_Color){193, 34, 161, 255})  // #c122a1
#define COLOR_MAGENTA4    ((SDL_Color){217, 33, 171, 255})  // #d921ab
#define COLOR_MAGENTA5    ((SDL_Color){228, 43, 166, 255})  // #e42ba6
#define COLOR_MAGENTA6    ((SDL_Color){237, 54, 150, 255})  // #ed3696

// General
#define COLOR_BLACK       ((SDL_Color){0, 0, 0, 255})
#define COLOR_WHITE       ((SDL_Color){255, 255, 255, 255})

// Background
#define COLOR_BACKGROUND  (COLOR_BASE0)

// Map
#define COLOR_LAND        (COLOR_SURFACE1)
#define COLOR_BORDER      (COLOR_BACKGROUND)
#define COLOR_SELECTED    (COLOR_SURFACE1)
#define COLOR_HOVER       (COLOR_SURFACE2)

// UI
#define COLOR_TEXT        (COLOR_TEXT0)
#define COLOR_PANEL       (COLOR_OVERLAY0)

// Convertion
static inline SDL_FColor to_fcolor(SDL_Color color) {
    return ((SDL_FColor){color.r/255.0f, color.g/255.0f, color.b/255.0f, color.a/255.0f});
}
