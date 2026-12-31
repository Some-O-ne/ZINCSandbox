#include <stdbool.h>
#ifndef HGapBuffer
#define HGapBuffer



struct GapBuffer {
    char* array;
    unsigned int arraySize;
    unsigned int gapStart;
    unsigned int gapEnd;
};


struct GapBuffer BufferMake(unsigned int gapSize);

struct GapBuffer BufferMakeEx(unsigned int gapSize, unsigned int gapStart, unsigned int gapEnd);

char BufferAt(struct GapBuffer *buffer, unsigned int index);

void BufferShiftGap(struct GapBuffer *buffer ,bool shiftToRight);

void BufferDouble(struct GapBuffer*buffer);

void BufferInsert(struct GapBuffer *buffer, char c);

void BufferDelete(struct GapBuffer *buffer);

unsigned int BufferLen(struct GapBuffer *buffer);

void BufferPrint(struct GapBuffer *buffer);
#endif/*HGapBuffer*/