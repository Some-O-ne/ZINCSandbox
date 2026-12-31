#include <SDL2/SDL.h>
#include <SDL2/SDL_main.h>

#include <Renderer/constants.h>
#include <Renderer/renderer.h>

#include <ScreenNavigator/navigator.h>
#include <Screens/MainMenu/mainmenu.h>

#include <Mouse/mouse.h>

#include <string.h>
#include <stdlib.h>

#include <emu_src/zinc.h>
#include <ZINC/executor.h>

#ifdef __linux__
    #include <unistd.h> 
    #define SDL_main main   
#else
    #include <libloaderapi.h>
    #include <windows.h>
#endif

SDL_Window *window;
SDL_Surface *windowSurface;
SDL_Surface *fontAtlas;
SDL_Surface *colrAtlas;

ZincEmu emu;



bool updateWindow = false;
bool running = true;

bool get_executable_path(char *buffer, size_t size)
{
    #ifdef __linux__
        int len = readlink("/proc/self/exe", buffer, size - 1);
        if (len != -1) {
            buffer[len] = '\0';
            return true;
        }
        return false;
    #else
        /* TODO: adapt for win 95 if this doesn't work on it? */
        return GetModuleFileName(NULL, buffer, (DWORD) size) > 0;
    #endif
}

void get_executable_directory(char *buffer) {
    size_t i = strlen(buffer);
    while (buffer[i] != '/' && buffer[i] != '\\') {
        i--;
    }
    buffer[++i] = '\0'; /* preserve end slash */
}

int SDL_main(int argc, char **argv) {
    zinc_emu_init(&emu);

    char game_path[512];
    if (!get_executable_path(game_path, sizeof(game_path))) {

        puts("Failed to get executable path.\n");
        return 1;
    }
    get_executable_directory(game_path);

    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL Initialization Failed: %s \n",SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow(
        "ZINC Sandbox",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN );

    if (!window) {
        printf("Window Initialization Failed: %s \n",SDL_GetError());
        return 1;
    }

    SDL_ShowCursor(SDL_DISABLE);
    windowSurface = SDL_GetWindowSurface( window );
    if (!windowSurface) {
        printf("Surface Acquisition Failed: %s \n",SDL_GetError());
        return 1;
    }

    unsigned int game_path_len = strlen(game_path); 

    strcat(game_path, "fontAtlas.bmp");
    fontAtlas = SDL_LoadBMP(game_path);
    SDL_SetColorKey(fontAtlas,SDL_ENABLE,0);

    game_path[game_path_len] = 'c';
    game_path[game_path_len + 1] = 'o'; 
    game_path[game_path_len + 2] = 'l';
    game_path[game_path_len + 3] = 'r';
    //printf("%s\n", game_path);
    colrAtlas = SDL_LoadBMP(game_path);

    if (!colrAtlas) {
        printf("Surface Acquisition Failed: %s \n",SDL_GetError());
        return 1;
    }

    colrAtlas = SDL_ConvertSurface(colrAtlas, windowSurface->format,0);
    fontAtlas = SDL_ConvertSurface(fontAtlas, windowSurface->format,0);
    InitColorPalette(colrAtlas);
    Navigator_Navigate(&MainMenuScreen);
    
    ComputeWorkLookup();

    uint64_t start,end;
    int32_t mx,my;
    mx=my=-1;
    uint32_t frame = 0;
    uint64_t freq = SDL_GetPerformanceFrequency();
    SDL_Event event;
    updateWindow = true;

    while (running) {
        if (frame >= FPS) {frame=0;}
        start = SDL_GetPerformanceCounter();
        
        ZINCFrameStep(frame);

        while(SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT: 
                    running = false;
                    break;
                case SDL_MOUSEMOTION:
                    mx = event.motion.x;
                    my = event.motion.y;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if(event.button.button == SDL_BUTTON_LEFT) {
                        Renderer_HandleLeftClick(NULL, false);
                        updateWindow = true;
                    }
                    break;
                default:
                    Navigator_ProcessEvent(&event);
            }
        }
        if(mx > 0 && my > 0) {
            DrawMouse(mx/8,my/16,false);
            updateWindow = true;
            mx=my=-1;
        }

        if (updateWindow) {
            SDL_UpdateWindowSurface(window);
            updateWindow = false;
        }   
        end = (SDL_GetPerformanceCounter()-start)/freq;
        //printf("%f %u\n",(SDL_GetPerformanceCounter()-start)/(double)freq*1000,tst);
        if(end < INVFPS) {SDL_Delay(INVFPS-end);}
        frame++;
        
    }
    SDL_DestroyWindow(window);
    window = NULL;
    windowSurface = NULL;
    SDL_Quit();

    return 0;
}   

void QuitZinc(void) { /*(Impossible Challenge)*/
    running = 0;
}