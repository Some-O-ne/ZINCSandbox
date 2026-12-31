#include <stdio.h>
#include <stdlib.h>

#include <Screens/Editor/gapbuffer.h>

inline unsigned int BufferLen(struct GapBuffer *buffer) {
    return buffer->arraySize - (buffer->gapEnd - buffer->gapStart) - 1;
}

struct GapBuffer BufferMake(unsigned int gapSize) {
    struct GapBuffer buf;
    buf.array = malloc(sizeof(char)*gapSize);
    buf.arraySize = gapSize;
    buf.gapStart = 0;
    buf.gapEnd = gapSize-1;
    return buf;
}

// possibly unsafe? 
struct GapBuffer BufferMakeEx(unsigned int gapSize, unsigned int gapStart, unsigned int gapEnd) {
    struct GapBuffer buf;
    buf.array = malloc(sizeof(char)*gapSize);
    buf.arraySize = gapSize;
    buf.gapStart = gapStart;
    buf.gapEnd = gapEnd;
    return buf;
}

void BufferShiftGap(struct GapBuffer *buffer ,bool shiftToRight) {
    if(shiftToRight && buffer->gapEnd == buffer->arraySize-1) {

        return;
    }
    if(!shiftToRight && buffer->gapStart == 0) {
        return;
    }

    if(shiftToRight) {
        buffer->array[buffer->gapStart] = buffer->array[buffer->gapEnd+1];
        //buffer->array[buffer->gapEnd+1] = 0;
        buffer->gapStart++;
        buffer->gapEnd++;
    }
    else {
        buffer->array[buffer->gapEnd] = buffer->array[buffer->gapStart-1];
        //buffer->array[buffer->gapStart-1] = 0;
        buffer->gapStart--;
        buffer->gapEnd--;
    }
}

void BufferDouble(struct GapBuffer*buffer) {
    unsigned int i = buffer->gapEnd+1;
    buffer->array = realloc(buffer->array,sizeof(char)*buffer->arraySize*2);
    
    while (i < buffer->arraySize) {
        buffer->array[i+buffer->arraySize] = buffer->array[i];
        i++;
    }

    buffer->gapEnd += buffer->arraySize;
    buffer->arraySize *= 2;

}

void BufferInsert(struct GapBuffer *buffer, char c) {

    buffer->array[buffer->gapStart] = c;
    buffer->gapStart++;

    if(buffer->gapStart > buffer->gapEnd) {
        BufferDouble(buffer);
    }

}

void BufferDelete(struct GapBuffer *buffer) {
    if(buffer->gapStart == 0) {
        return;
    }

    buffer->gapStart--;
}



char BufferAt(struct GapBuffer *buffer, unsigned int index) {
    if (index >= BufferLen(buffer)) {
        printf("Program tried to access index outside the gap buffer %p: len=%u, index=%u\n",(void*)buffer,BufferLen(buffer),index);
        abort();
    }
    return index >= buffer->gapStart ? buffer->array[index+(buffer->gapEnd-buffer->gapStart)+1] : buffer->array[index];
    //return index >= buffer->gapStart ? index+(buffer->gapEnd-buffer->gapStart)+1 : index;
}

inline unsigned int BufferComputeIndexAt(struct GapBuffer *buffer,unsigned int index) {
    return index >= buffer->gapStart ? index+(buffer->gapEnd-buffer->gapStart)+1 : index;
}
void BufferPrint(struct GapBuffer *buffer) {
    unsigned int i = 0;
    
    while(i < buffer->gapStart) {

        printf("%c",buffer->array[i] == '\n' ? '*' : buffer->array[i] );
        i++;
    }

    while(i <= buffer->gapEnd) {
        printf("_");
        i++;
    }
    while(i < buffer->arraySize) {

        printf("%c",buffer->array[i] == '\n' ? '*' : buffer->array[i] );
        i++;
    }
    printf("\n");
}
/*
int main() {
    struct GapBuffer buf = makeBuffer(1);
    printf("%d\n",BufferLen(&buf));
    BufferPrint(&buf);

    BufferInsert(&buf,'a');
        printf("%d\n",BufferLen(&buf));
    BufferPrint(&buf);

    BufferInsert(&buf,'b');
        printf("%d\n",BufferLen(&buf));
    BufferPrint(&buf);

    BufferInsert(&buf,'c');
        printf("%d\n",BufferLen(&buf));
    BufferPrint(&buf);

    BufferShiftGap(&buf,false);
    BufferPrint(&buf);

    BufferShiftGap(&buf,false);
    BufferPrint(&buf);


    BufferDouble(&buf);
        BufferInsert(&buf,'c');

    BufferPrint(&buf);
    printf("%d\n",BufferLen(&buf));

}
*/