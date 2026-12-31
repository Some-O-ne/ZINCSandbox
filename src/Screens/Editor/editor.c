#include <Screens/screen.h>
#include <ScreenNavigator/navigator.h>
#include <Screens/Editor/editor.h>

#include <SDL2/SDL.h>

#include <emu_src/zinc.h>
#include <ZINC/executor.h>

#include <Screens/MainMenu/mainmenu.h>


#include <Renderer/constants.h>
#include <Renderer/renderer.h>
#include <Renderer/blitter.h>

#include <Screens/Editor/gapbuffer.h>
#include <Screens/Editor/textbuffer.h>


#include <UIElements/base.h>
#include <UIElements/button.h>

static bool BackButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;
    onChange=NULL;
    Navigator_Navigate(&MainMenuScreen);
    return true;
}

static struct TextBuffer textBuffer;

static struct UIElement root;
static struct UIElement EditorCodeLabel;
static struct UIElement testlabel;

static struct UIElement BackButton = {
    .data={.button={
        .text=ButtonText("Back"),
        .OnClick=&BackButtonClick}
    },&root,Button,BLACK,BRIGHT_WHITE,0,0}; 

static struct UIElement EditorBox = {
    .data={.box={
        .width=78,
        .height = 17,
        .title = "[ Code ]",
        .content=&EditorCodeLabel
    }},
    &root,Box,.bg=BLACK,.fg=WHITE,.x=0,.y=1
};

static char statusBarStr[70] = "";

static bool isDebuggerOpen = false;

static struct UIElement StatusBar = {
    .data={.label={statusBarStr}},&root, Label, .bg=BLACK,.fg=CYAN,.x=10,.y=0
};


static struct UIElement DebugBox = {
    .data={.box={
        .width=16,
        .height=26,
        .title= "Zn DBG",
        .content=NULL
    }},
    &root,Box,.bg=BLACK,.fg=WHITE,.x=62,.y=1
};

static struct UIElement LogBox = {
    .data={.box={
        .width=78,
        .height = 7,
        .title = "[ Log ]",
        .content=&testlabel
    }},
    &root,Box,.bg=BLACK,.fg=WHITE,.x=0,.y=20
};

static struct UIElement shortcutlabel = {
    .data={.label={" [F2 \x1B\x1A DBG] [F5 \x10] [F6 ||/\x10] [F7 \xFE] [F8 IPS\x1E (F8+SHIFT IPS\x1F)]"}},&root,Label,.bg=BLACK,.fg=BRIGHT_BLUE,.x=0,.y=29
};

static const char *REGS[] =
    { "A", "B", "C", "D", "IP", "SS", "SO", "MS", "I", "O", "ST" };

static const char hex[]="0123456789ABCDEF";

static unsigned short startSector = 0;

static struct UIElement testlabel = {
    .data={.label={"ze levels vont be made until morale improves"}},&LogBox, Label, .bg=BLACK,.fg=RED,.x=1,.y=21
};

static struct UIElement EditorCodeLabel = {
    .data={.codelabel={
        .buf=&textBuffer
    }},
    &EditorBox,CodeLabel,.bg=BLACK,.fg=WHITE,.x=1,.y=2
};

static struct UIElement root = {.data={.container={
    .children=children_array(5,&BackButton,&EditorBox,&LogBox,&StatusBar,&shortcutlabel)}
    },.type=Container};


static bool contentChanged = false;

static void ProcessTextInput(SDL_Event *event) {
    unsigned int i = 0;
    if(SDL_GetModState() & KMOD_ALT) {
        SDL_StopTextInput();
    }


    else {
        while(event->text.text[i] != '\0') {
            AppendChar(&textBuffer,event->text.text[i]);
            i++;
        }
    }
    contentChanged = true;
}

static char buf[13];
static void DebugRender(void) {
    //ill be honest i should've made the debugger a separate UIElement as with the CodeLabel
    // but i didnt like the idea in the first place 
    if(!isDebuggerOpen) { return;}
    unsigned char i = 0;
    bool isRunning=IsZINCRunning();
    unsigned char x,y;
    x=DebugBox.x+1;
    y=DebugBox.y+1;
    
    BlitStr("IPS:",MAGENTA,BLACK,x,y);
    x+=5;
    snprintf(buf,12,"%u ",ZINCGetIPS());
    BlitStr(buf,BRIGHT_MAGENTA,BLACK,x,y);
    x-=5;
    y++;
    BlitStr("Status:",isRunning? GREEN : RED,BLACK, x,y);
    x+=8;
    BlitStr(isRunning ? "Running" : "Halted ",isRunning? BRIGHT_GREEN : BRIGHT_RED,BLACK, x,y);
    y+=2;
    x-=8;

    for(; i < ZINC_NUM_REGS; i++) {
        BlitStr(REGS[i],BRIGHT_CYAN,BLACK,x,y);
        x+=4;
        snprintf(buf,5,"%04X",emu.regs[i]);
        BlitStr(buf,BRIGHT_GREEN,BLACK,x,y);
        x+=6;
        snprintf(buf,7,"%05u",emu.regs[i]);
        BlitStr(buf,BRIGHT_YELLOW,BLACK,x,y);
        x-=10;
        y++;
    }
    y++;
    register unsigned  char b,curInst;
    for(i=0;i < 64; i++) {
        b = emu.ram[startSector+i];
        curInst = emu.regs[REG_IP] == i/8 && isRunning;
        BlitChar(hex[b/16],curInst ? BRIGHT_CYAN : BRIGHT_BLUE,BLACK,x,y);
        x++;
        BlitChar(hex[b%16],curInst ? BRIGHT_CYAN : BRIGHT_BLUE,BLACK,x,y);
        x++;
        if(x>=78) {y++; x-=16;}
    }
    y++;


    snprintf(buf, 13 , "Start: %04X ", startSector);
    BlitStr(buf,BRIGHT_MAGENTA,BLACK,x,y);

    y++;

    BlitStr("F9 +1 +SHIFT -1",BRIGHT_MAGENTA,BLACK,x,y);
    contentChanged=true;
}

static void ProcessKeyDown(SDL_Event *event) {
    unsigned int gp = textBuffer.text.gapStart;
    
    // if(SDL_GetModState() & KMOD_CTRL) {
    // switch(event->key.keysym.sym) {
    //     case SDLK_F5:
    // }
    // }
    
    switch(event->key.keysym.sym) {
        case SDLK_RIGHT:    
            CursorRight(&textBuffer);
            break;
        case SDLK_LEFT:
            CursorLeft(&textBuffer);
            break;
        case SDLK_UP:
            CursorUp(&textBuffer);
            break;
        case SDLK_DOWN:
            CursorDown(&textBuffer);
            break;
        case SDLK_RETURN:
            AppendChar(&textBuffer,'\n');
            break;
        case SDLK_BACKSPACE:
            DeleteChar(&textBuffer); 
            break;
        case SDLK_F2:
            isDebuggerOpen = !isDebuggerOpen;
            if(isDebuggerOpen) {
                array_push(root.data.container.children,struct UIElement*, &DebugBox);
            }
            else {
                array_size(root.data.container.children)--; 
            }
            LogBox.data.box.width+=isDebuggerOpen ? -DebugBox.data.box.width-2 : DebugBox.data.box.width+2;
            EditorBox.data.box.width+=isDebuggerOpen ? -DebugBox.data.box.width-2 : DebugBox.data.box.width+2;
            ClearScreen();
            Renderer_Render(&root);

            if(isDebuggerOpen) {DebugRender();}
            break;
        case SDLK_F6:
            if(IsZINCRunning()) {ZINCPause();}
            else{ZINCStart();}
            break;
        case SDLK_F7:
            ZINCHalt();
            break;
        case SDLK_F8: // increment IPS on F8, decrement on Alt+F8
            ZINCChangeIPS(1,SDL_GetModState() & KMOD_SHIFT);
            break;
        case SDLK_F9:
            startSector += SDL_GetModState() & KMOD_SHIFT ? -64 : 64;
            if(isDebuggerOpen) {DebugRender();}
            return;
        case SDLK_F5: ; // semicolon for portability because declaration after label is a C23 extension
            if(IsZINCRunning()) { break;} // incase the user is smart enough to press execute WHILE THE PROGRAM IS EXECUTING
            // HACK: naive iterative EOF reaching
            // meh this should be optimized into a separate function that does everything in constant time but i dont have the time for it
            unsigned int untilEnd = textBuffer.text.arraySize-1-textBuffer.text.gapEnd;
            unsigned int i = 0;
            for(;i<untilEnd;i++) {
                CursorRight(&textBuffer);
            }
            // HACK: you get it
            // hehe i should just bake this into the assembler but abhi wrote it like hyeroglyphics and i dont understand anything sooo
            // and yes the players WILL forget to write the halt
            static const char addon[6] = "\nhalt";
            for(i = 0; i < sizeof(addon); i++) {
                AppendChar(&textBuffer,addon[i]);
            }

            ZINCHalt(); 
            ZincAsmResult res = zinc_assemble(textBuffer.text.array);
            zinc_emu_load(&emu,res.bytes,res.length);

            ZINCStart();

            //  part of the same hack but reversed
            for(i = 0; i < sizeof(addon); i++) {
                DeleteChar(&textBuffer);
            }
            for(i = 0;i < untilEnd; i++) {
                CursorLeft(&textBuffer);
            }
            break;
        default:
            SDL_StartTextInput();
            break;
    }

    contentChanged = gp != textBuffer.text.gapStart ;

}


static void RenderCycle(void) {
    if(!contentChanged) {
        return;
    }


    //printf("startx = %d, starty= %d\n",EditorCodeLabel.data.codelabel.startX,EditorCodeLabel.data.codelabel.startY);

    snprintf(statusBarStr, sizeof statusBarStr, "x:%u y:%u, usage:%uB, gap:%uB ",
        TextBufferColumn(textBuffer),
        TextBufferRow(textBuffer),
        textBuffer.text.arraySize,
        textBuffer.text.gapEnd-textBuffer.text.gapStart
    );

    Renderer_Render(&StatusBar);
    Renderer_Render(&EditorCodeLabel);
    contentChanged = false;
}

static void onEvent(SDL_Event *event){
    if (event->type != SDL_KEYDOWN && event->type != SDL_TEXTINPUT) {return;}
    
    switch (event->type) {
        case SDL_TEXTINPUT: ProcessTextInput(event); break;
        case SDL_KEYDOWN: ProcessKeyDown(event); break;
    }

        RenderCycle();


}

static void initializeScreen(void) {
    textBuffer= (struct TextBuffer)TextBufferMake();
    textBuffer.lineMap.array[0]=0;

    onChange=DebugRender;
}   



static void preRender(void) {
    onChange=DebugRender;
    if(isDebuggerOpen) {DebugRender();}
    SDL_StartTextInput();
}

struct Screen EditorScreen = {&root,&onEvent,&initializeScreen,&preRender,0};

