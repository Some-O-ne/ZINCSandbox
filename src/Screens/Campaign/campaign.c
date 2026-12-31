#include <Screens/screen.h>
#include <ScreenNavigator/navigator.h>
#include <Screens/Campaign/campaign.h>

#include <Screens/MainMenu/mainmenu.h>

#include <Renderer/constants.h>

#include <array.h>

#include <UIElements/base.h>
#include <UIElements/button.h>


static struct UIElement root;

static bool BackButtonClick(unsigned char x,unsigned char y) {
    (void)x;
    (void)y;
    Navigator_Navigate(&MainMenuScreen);
    return true;
}


static struct UIElement BackButton = {
    .data={
        .button={
            .text=ButtonText("Back"),
            .OnClick=&BackButtonClick}
        },
    &root,.type=Button,BLACK,BRIGHT_WHITE,2,0}; 

static struct UIElement labeltest = {
    .data={
        .label={
            .text="Here be levels"
        }
    },&root,.type=Label,WHITE,BLACK,1,1};

static struct UIElement boxtest = {
    .data={
        .box={
            .width=35,
            .height=5,
            .content = &labeltest,
            .title = "Here be levels"
        }
    },&root,Box,WHITE,BLACK,1,1};


static struct UIElement root = {.data={.container={.children=children_array(2,&BackButton,&boxtest)}},.type=Container};

static void initializeScreen(void) {
    
}


struct Screen CampaignScreen = {.rootElement=&root,.Init=&initializeScreen,.initialized=false};

