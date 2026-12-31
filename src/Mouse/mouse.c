#include <SDL2/SDL.h>
#include <Renderer/constants.h>
#include <Mouse/mouse.h>

SDL_Rect lastMouseRect = {0,0,8,16};
SDL_Rect mouseRect = {0,0,8,16};

bool skipLastCellInvert = false;

void invertCell(SDL_Rect cell) {
    unsigned short x,y;
    unsigned int* pixels; /*"pitch"? "alignment"? "screen format"? hmmm, yea thats a problem for Later:tm: */
    SDL_LockSurface(windowSurface);
    pixels = (unsigned int*)windowSurface->pixels;

    for(y = cell.y; y< cell.y+cell.h;y++) {
        for(x = cell.x; x < cell.x+cell.w;x++ ) {
            unsigned int* pixel = &pixels[y*windowSurface->w+x];
            *pixel = ~*pixel;
        }
    }

    SDL_UnlockSurface(windowSurface);
}

void DrawMouse(unsigned char x, unsigned char y, bool rerender) {
    if(x >= 80 || y >= 30) {
        printf("Invalid Mouse Posiiton: %d %d\n",x,y);
        return;
    }

    mouseRect.x = x*8; /* x:0-80, y:0-30*/
    mouseRect.y = y*16;
    
    
    if (!rerender && lastMouseRect.x == mouseRect.x && lastMouseRect.y == mouseRect.y) {
        return;
    }

    invertCell(mouseRect);
    if(!skipLastCellInvert){
        invertCell(lastMouseRect);
    }
    lastMouseRect = mouseRect;
    skipLastCellInvert = false;
}

void Mouse_SkipLastCellInvert(void) {
    skipLastCellInvert = true;
}

inline struct MousePos GetMousePos(void) {
    struct MousePos pos;
    pos.x = mouseRect.x/8;
    pos.y = mouseRect.y/16;
    return pos;
}
