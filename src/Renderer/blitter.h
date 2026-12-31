#ifndef HBlitter
#define HBlitter

#include <SDL2/SDL.h>
#include <Renderer/constants.h>
void BlitChar(char c, unsigned char fg, unsigned char bg, unsigned char x, unsigned char y);
void BlitStr(const char* str, unsigned char fg, unsigned char bg,unsigned char x, unsigned char y);
void ColorRect(unsigned char c, unsigned char x,unsigned char y,unsigned char w,unsigned char h );

#endif/*HBlitter*/