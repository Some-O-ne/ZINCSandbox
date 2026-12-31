#include <Screens/screen.h>
#include <ScreenNavigator/navigator.h>
#include <Screens/MainMenu/mainmenu.h>

#include <Screens/Campaign/campaign.h>
#include <Screens/Editor/editor.h>

#include <Renderer/constants.h>
#include <Renderer/renderer.h>
#include <Renderer/blitter.h>

#include <array.h>

#include <UIElements/base.h>
#include <UIElements/button.h>

static bool CampaignButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;
    Navigator_Navigate(&CampaignScreen);
    return true;
}

static bool SandboxModeButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;

    Navigator_Navigate(&EditorScreen);
    return true;
}

static bool SettingsButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;
    return true;
}

static bool QuitButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;

    QuitZinc();
    return true;
}


static struct UIElement root;

static struct UIElement labels[2] = {
    {.data={.label={.text="ZINC Sandbox Version 0.128 "}},&root,Label,BRIGHT_WHITE,BLACK,2,1},
    {.data={.label={.text="(C) Copyright ZINC Technologies SAS 1983"}},&root,Label,BRIGHT_WHITE,BLACK,3,2}
};
static struct UIElement buttons[4] = {
    {.data={.button={.text=ButtonText("Campaign"),.OnClick=&CampaignButtonClick}},&root,Button,BRIGHT_BLUE,BRIGHT_CYAN,2,14},
    {.data={.button={.text=ButtonText("Sandbox Mode"),.OnClick=&SandboxModeButtonClick}},&root,Button,BLUE,BRIGHT_BLUE,2,17},
    {.data={.button={.text=ButtonText("Settings"),.OnClick=&SettingsButtonClick}},&root,Button,MAGENTA,BRIGHT_MAGENTA,2,20},
    {.data={.button={.text=ButtonText("Quit"),.OnClick=&QuitButtonClick}},&root,Button,RED,BRIGHT_RED,2,23},
};

static struct UIElement root = {.type=Container,
    .data={.container={.children=
    children_array(6, 
        &labels[0],
        &labels[1],
        &buttons[0],
        &buttons[1],
        &buttons[2],
        &buttons[3])}}};





static void onEvent(SDL_Event *event){
    (void)event;
}

static void initializeScreen(void) {

}

static void preRender(void) {
    unsigned char x,y,i;

    for (i=1;i<255;i++){
        BlitChar((char)(i),15,0,65+i%9,i/9);
    }


    for(x = 0;x < 48;x++){
        for(y=5;y<8;y++) {
            BlitChar(' ',0,x/6%15,x+2,y);
        }
    }

    for(x = 0;x < 48;x++){
        for(y=8;y<11;y++) {
            BlitChar(' ',0,x/6%15 + 8,x+2,y);
        }
    }

}

struct Screen MainMenuScreen = {&root,&onEvent,&initializeScreen,&preRender,0};

