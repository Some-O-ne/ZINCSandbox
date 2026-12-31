#ifndef HScreen
#define HScreen

#include <UIElements/base.h>
#include <SDL2/SDL.h>


struct Screen {
    struct UIElement* rootElement;
    void (*onEvent)(SDL_Event *event);
    void (*Init)(void);
    void (*PreRender)(void);
    char initialized;
};

#define CreateScreen(initPointer) (struct Screen){NULL,NULL,initPointer,0};

#endif/*HScreen*/