#include <Renderer/constants.h>

unsigned int colors[16] = {0};

void InitColorPalette(SDL_Surface *colorAtlas) {
    //*colors = *(Uint32*)colorAtlas->pixels;
    Uint32* pixels = (Uint32*)colorAtlas->pixels;

    for(int i = 0; i < 16; i++) {
        colors[i] = pixels[i];
    }

    
    /*
    colors[0] = MapRGB(0, 0, 0);
    colors[1] = MapRGB(0, 0, 170);
    colors[2] = MapRGB(0, 170, 0);
    colors[3] = MapRGB(0, 170, 170);
    colors[4] = MapRGB(170, 0, 0);
    colors[5] = MapRGB(170, 0, 170);
    colors[6] = MapRGB(170, 85, 0);
    colors[7] = MapRGB(170, 170, 170);
    colors[8] = MapRGB(85, 85, 85);
    colors[9] = MapRGB(85, 85, 255);
    colors[10] = MapRGB(85, 255, 85);
    colors[11] = MapRGB(85, 255, 255);
    colors[12] = MapRGB(255, 85, 85);
    colors[13] = MapRGB(255, 85, 255);
    colors[14] = MapRGB(255, 255, 85);
    colors[15] = MapRGB(255, 255, 255);
    */
}
