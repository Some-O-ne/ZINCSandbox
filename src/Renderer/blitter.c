    /* Here lies the first and the thinnest layer of abstraction for the terminal */

    #include <SDL2/SDL.h>
    #include <Renderer/constants.h>
    #include <Mouse/mouse.h>

    SDL_Rect character = {0,0,8,16};
    SDL_Rect atlasChar = {0,0,8,16};

    void BlitChar(char c, unsigned char fg, unsigned char bg, unsigned char x, unsigned char y) {
        unsigned char r,g,b;    
        struct MousePos pos = GetMousePos();

        atlasChar.x = (((unsigned char)c)%16)*8;
        atlasChar.y= (((unsigned char)c)/16)*16;
        character.x = x*8;
        character.y = y*16;
        SDL_FillRect(windowSurface,&character,colors[bg]); 
        
        SDL_GetRGB(colors[fg],windowSurface->format,&r,&g,&b);
        SDL_SetSurfaceColorMod(fontAtlas,r,g,b);
        SDL_BlitSurface(fontAtlas,&atlasChar,windowSurface,&character);
        if (pos.x==x && pos.y==y) {
            Mouse_SkipLastCellInvert();
            DrawMouse(x,y,true);
        }

        //1printf("blitchar: %c %d %d %d %d\n",c,fg,bg,x,y);
        updateWindow = true;

    }

    void BlitStr(char* str, unsigned char fg, unsigned char bg,unsigned char x, unsigned char y) {
        int i;
        for (i = 0; str[i] != 0;i++) {
            if (x >= 80) {
                return;
            }
            BlitChar(str[i],fg,bg,x,y);
            x += 1;


        }
    }

    void ColorRect(unsigned char c, unsigned char x,unsigned char y,unsigned char w,unsigned char h ) {
        SDL_Rect r;
        struct MousePos pos = GetMousePos();
        r.x = x*8;
        r.y = y*16;
        r.w = w*8;
        r.h = h*16;
        SDL_FillRect(windowSurface,&r,colors[c]); 
        if (pos.x>=x && pos.y>=y && pos.x<x+w && pos.y<y+h) {
            Mouse_SkipLastCellInvert();
            DrawMouse(pos.x,pos.y,true);
        }
    }