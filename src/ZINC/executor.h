#ifndef HZINCEexecutor
#define HZINCEexecutor

#include <emu_src/zinc.h>

 void ComputeWorkLookup(void);
 void ZINCFrameStep(uint32_t frame);
void ZINCStart(void);
 void ZINCChangeIPS(unsigned int ips,bool subtract);
 void ZINCPause(void);
 void ZINCHalt(void);
bool IsZINCRunning(void);
unsigned int ZINCGetIPS(void);



struct EmuState {
    unsigned int IPS;
    bool isRunning;
    
};

// will be plugged into by the testing program

extern void (*onHalt)(void);
extern void (*onChange)(void);
// no need to support external writes for now
//extern struct EmuState state;
#endif