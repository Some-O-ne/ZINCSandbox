#ifndef HTextBuffer
#define HTextBuffer

#include <Screens/Editor/gapbuffer.h>
// TextBuffer.lineMap.gapStart = 0 is an invalid state, gotta be atleast 1
// linemap addressing: lineMap.gapStart-1 for current line, aka look-back
struct TextBuffer {
    struct GapBuffer text;
    struct GapBuffer lineMap;
    unsigned char column;
};

#define TextBufferRow(buf) buf.lineMap.gapStart
#define TextBufferColumn(buf) buf.column

#define LineMapCurrent(buf) buf->lineMap.array[buf->lineMap.gapStart-1]
#define LineMapCurrentMod(buf,mod) buf->lineMap.array[buf->lineMap.gapStart-1+mod]
#define LineMapPrev(buf) buf->lineMap.array[buf->lineMap.gapStart-2]
#define LineMapNext(buf) buf->lineMap.array[buf->lineMap.gapStart]

#define CurrentCharacter(buf) buf->text.array[buf->text.gapStart]

#define TextBufferMake() {.text=BufferMake(16),.lineMap=BufferMakeEx(16,1,15),.column=0}

void PrintTextBuffer(struct TextBuffer* buf);
void AppendChar(struct TextBuffer* buf, char c);
void DeleteChar(struct TextBuffer* buf);
void CursorRight(struct TextBuffer* buf);
void CursorLeft(struct TextBuffer* buf);
void CursorUp(struct TextBuffer* buf);
void CursorDown(struct TextBuffer* buf);

#endif/*HTextBuffer...*/
