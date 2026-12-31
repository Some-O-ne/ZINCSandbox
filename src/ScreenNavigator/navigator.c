

#include <ScreenNavigator/navigator.h>
#include <Renderer/renderer.h>
#include <Renderer/constants.h>

#include <Screens/screen.h>

struct Screen* currentScreen;

void Navigator_Navigate(struct Screen *to ) {
    if (!to->initialized && to->Init != NULL) {
        to->Init();
        to->initialized = true;
    }


    currentScreen = to;
    
    ClearScreen();

    if(to->PreRender != NULL){
        to->PreRender();
    }

    Renderer_SetRootElement(currentScreen->rootElement);

}


void Navigator_ProcessEvent(SDL_Event *event) {
    if (currentScreen==NULL || currentScreen->onEvent == NULL) {
        return;
    }
    currentScreen->onEvent(event);
}