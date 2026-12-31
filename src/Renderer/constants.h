#ifndef HRenderConstants
#define HRenderConstants

#include <SDL2/SDL.h>
#include <stdio.h>
#include <UIElements/base.h>
#include <Mouse/mouse.h>
#include <emu_src/zinc.h>
void InitColorPalette(SDL_Surface *colorAtlas);
void QuitZinc(void);

/*unsigned int colors[16];*/

enum ColorPalette {
    BLACK,
    BLUE,
    GREEN,
    CYAN,
    RED,
    MAGENTA,
    BROWN,
    WHITE,
    DARK_GREY,
    BRIGHT_BLUE,
    BRIGHT_GREEN,
    BRIGHT_CYAN,
    BRIGHT_RED,
    BRIGHT_MAGENTA,
    BRIGHT_YELLOW,
    BRIGHT_WHITE
};

extern unsigned int colors[];
extern SDL_Surface* windowSurface;
extern SDL_Surface* fontAtlas;
extern SDL_Window* window;
extern ZincEmu emu;
extern bool updateWindow;

#define FPS 60
#define INVFPS 1000/FPS

#define ClearScreen() \
    struct MousePos pos = GetMousePos(); \
    SDL_FillRect(windowSurface,NULL,colors[BLACK]); \
    Mouse_SkipLastCellInvert();\
    DrawMouse(pos.x,pos.y,true);
#define MapRGB(r,g, b) SDL_MapRGB(windowSurface->format, r,g,b);
#define CMapRGB(c) SDL_MapRGB(windowSurface->format, c.r,c.g,c.b);
#define RGB2Color( r, g, b ) (SDL_Color){r,g,b};

#define BLACK 0
#define BLUE 1
#define GREEN 2
#define CYAN 3 
#define RED 4
#define MAGENTA 5
#define BROWN 6
#define WHITE 7
#define DARK_GREY 8
#define BRIGHT_BLUE 9
#define BRIGHT_GREEN 10
#define BRIGHT_CYAN 11
#define BRIGHT_RED 12 
#define BRIGHT_MAGENTA 13
#define BRIGHT_BROWN 14
#define BRIGHT_WHITE 15

#define FONT_PT_SIZE 18

#endif/*HRenderConstants*/

