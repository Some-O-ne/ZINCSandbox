#ifndef HMouse
#define HMouse

void DrawMouse(unsigned char x, unsigned char y,bool force);

struct MousePos {
    unsigned char x;
    unsigned char y;
};

struct MousePos GetMousePos(void);
void Mouse_SkipLastCellInvert(void);

#endif/*HMouse*/