
#include <Screens/Editor/textbuffer.h>
#include <limits.h>
#include <stdio.h>

// TextBuffer.lineMap.gapStart = 0 is an invalid state, gotta be atleast 1
// linemap addressing: lineMap.gapStart-1 for current line, aka look-back


void PrintTextBuffer(struct TextBuffer* buf) {
    char c;
    printf("TextBuffer: column=%u, row=%u\n ", buf->column, buf->lineMap.gapStart-1);

    for(unsigned int i =0; i < BufferLen(&buf->text);i++) {
        c = BufferAt(&buf->text,i);
        if(c == '\n') {
            printf(buf->text.gapStart == i ? "|↵|" : "↵");
            continue;
        }
        printf(buf->text.gapStart == i ? "|%c|" : "%c",BufferAt(&buf->text,i));
    }
    printf("\nLineMap (%u Lines):\n",BufferLen(&buf->lineMap));
    for(unsigned int i =0; i < BufferLen(&buf->lineMap);i++) {
        printf("%u: %u chars long\n",i,(unsigned char)BufferAt(&buf->lineMap,i));
    }

}

void AppendChar(struct TextBuffer* buf, char c) {
    if((unsigned char)LineMapCurrent(buf) == UCHAR_MAX) {
            return;
        }
    BufferInsert(&buf->text,c);

    if (c=='\n') {
        
        unsigned char lineLen = LineMapCurrent(buf);
        LineMapCurrent(buf)=buf->column;
        BufferInsert(&buf->lineMap,lineLen-buf->column);
        buf->column=0;
    }
    else {
        buf->column++;
        LineMapCurrent(buf)++;
    }
}


void DeleteChar(struct TextBuffer* buf) {
    if( (buf->column==0 && buf->lineMap.gapStart==1) || // <- preventing a sigfault when you type smth and try to delete at x=0 y=0
        BufferLen(&buf->text) == 0 
        ) {return;} 
    BufferDelete(&buf->text);

    if(buf->column==0) {
        
        buf->column = LineMapPrev(buf);

        BufferDelete(&buf->lineMap);
        LineMapCurrent(buf)+=LineMapNext(buf);
        
        
    }
    else {
        LineMapCurrent(buf)--;  
        buf->column--;
    }
    
}


void CursorRight(struct TextBuffer* buf) {
    if(buf->text.gapEnd==buf->text.arraySize-1) {return;} // same as below but it cycled the column valued i++ % len if you pressed right at the end
    
    BufferShiftGap(&buf->text,true);
    
    if(buf->column==LineMapCurrent(buf)) {
        BufferShiftGap(&buf->lineMap,true);
        buf->column = 0;
    }
    else {
        buf->column++;
    }
}


void CursorLeft(struct TextBuffer* buf) {
    if(buf->text.gapStart==0) {return;} // it segfaulted if you pressed left at the start of the text, and i had too little executive function to figure out why, therefore :3
    // patched causation with a correlation
    BufferShiftGap(&buf->text,false);
    
    if(buf->column==0) {
        BufferShiftGap(&buf->lineMap,false);
        buf->column = LineMapCurrent(buf);
    }
    else {
        buf->column--;
    }
}

void CursorUp(struct TextBuffer* buf) {
    unsigned int reps;
    if(buf->lineMap.gapStart==1) {
        reps = buf->text.gapStart;
        buf->column = 0;
    }
    else if (buf->column >= LineMapPrev(buf)) {
        BufferShiftGap(&buf->lineMap,false);
        reps = buf->column + 1;
        buf->column = LineMapCurrent(buf);
        
    }
    else {
        reps = LineMapPrev(buf) + 1;     
        BufferShiftGap(&buf->lineMap,false);
    }
    
    for (unsigned int i = 0; i < reps; i++) {
        BufferShiftGap(&buf->text,false);
    }

    
}

void CursorDown(struct TextBuffer* buf) {
    unsigned int reps;
    if(buf->lineMap.gapEnd==buf->lineMap.arraySize-1) {
        reps = buf->text.arraySize-1-buf->text.gapEnd;
        buf->column = LineMapCurrent(buf);
    }
    else if (buf->column >= LineMapNext(buf)) {
        // REMEMBER PEOPLE
        // DO NOT FORGET WHAT LINE YOU ARE ON
        reps = (LineMapCurrent(buf)+1)-buf->column+LineMapNext(buf);
        BufferShiftGap(&buf->lineMap,true); // <- this was placed before the reps line and has caused 4 hours of headaches
        buf->column = LineMapCurrent(buf);
        
    }
    else {
        reps =  LineMapCurrent(buf) + 1;     
        BufferShiftGap(&buf->lineMap,true);
    }
    
    for (unsigned int i = 0; i < reps; i++) {
        BufferShiftGap(&buf->text,true);
    }

}



// int main() {
//     struct TextBuffer buf = TextBufferMake();

//     for(unsigned int i = 0; i < 3; i++) {
//         AppendChar(&buf,'a'+i);

//     }
//     AppendChar(&buf,'\n');

//     for(unsigned int i = 0; i < 6; i++) {
//         AppendChar(&buf,'b');
        
//     }

//     for(unsigned int i = 0; i < 10; i++) {CursorLeft(&buf);}

//     for(unsigned int i = 0; i < 10; i++) {CursorRight(&buf); }
//     PrintTextBuffer(&buf);
//     CursorUp(&buf);
//     PrintTextBuffer(&buf);
//     CursorDown(&buf);
//     PrintTextBuffer(&buf);
//     CursorDown(&buf);
//     PrintTextBuffer(&buf);
//     CursorDown(&buf);
//     PrintTextBuffer(&buf);
// }