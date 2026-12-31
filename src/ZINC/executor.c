#include <Renderer/constants.h>
#include <ZINC/executor.h>
#include <emu_src/zinc.h>

struct EmuState state = {.isRunning=false, .IPS=1};

void (*onHalt)(void);
void (*onChange)(void);

static uint32_t work[FPS] = {0};

 void ComputeWorkLookup(void) {
    uint32_t i = 0;
    for(; i < FPS; i++) {
        work[i]=state.IPS/FPS;
    }
    for (i = 1; i <= state.IPS%FPS; i++) {
        work[FPS*i/(state.IPS+1)]++;
    }
} 

 void ZINCChangeIPS(unsigned int ips,bool subtract) {
    if(subtract&& ips > state.IPS) {return;}
    if(subtract) {state.IPS-=ips;}
    else {state.IPS += ips;}
    ComputeWorkLookup();
    if(onChange != NULL) {onChange();}
}

unsigned int ZINCGetIPS(void) {
    return state.IPS;
}
bool IsZINCRunning(void) { return state.isRunning;}
// im sorry but this is your fault if you call start on a halted emulator
void ZINCStart(void) {
    state.isRunning = true;
    if(onChange != NULL) {onChange();}
}


 void ZINCHalt(void) {
    state.isRunning = false;
    zinc_emu_reset(&emu);
    if(onChange != NULL) {onChange();}

}
// yup the only difference is resetting the emulator state
 void ZINCPause(void) {
    state.isRunning = false;
    if(onChange != NULL) {onChange();}
}

void ZINCFrameStep(uint32_t frame) {
    if(!state.isRunning) {return;}
    register unsigned int steps = work[frame];

    static ZincStepResult res;
    while(steps > 0) {
        res = zinc_emu_step(&emu);
        if(res == STEP_HALT) {
            state.isRunning = false;
            if(onHalt!= NULL) {onHalt();} 
            break;
        }
        steps--;
    }
    if(onChange != NULL && work[frame] > 0) {
        onChange();
    }
    

}