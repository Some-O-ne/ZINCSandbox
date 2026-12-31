
#include <Renderer/blitter.h>
#include <UIElements/base.h>
#include <Renderer/constants.h>
#include <stdio.h>
#include <array.h>
#include <Renderer/renderer.h>
#include <Mouse/mouse.h>
#include <string.h>


// #define min_BY_WRITING_THIS_I_HEREBY_DECLARE_THAT_THE_ARGUMENTS_WONT_HAVE_SIDE_EFFECTS_BECAUSE_OF_DOUBLE_EVALUATION(a,b) (((a)<(b))))
#define DOUBLE_EVALUATED_min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))

struct UIElement* rootElement;

bool IsElementInCurrentTree(struct UIElement* el ){
    if(el==NULL) {return false;}
    while(el->parent) {
        el = el->parent;
    }
    return el == rootElement;
}

static SDL_Rect GetElementDimensions(struct UIElement* el) {
    struct SDL_Rect dimensions = {0,0,80,30};
    if(el == NULL) {
        return dimensions;
    }
    switch (el->type) {
        case Label:
            dimensions.x = el->x;
            dimensions.y = el->y;
            dimensions.w = strlen(el->data.label.text);
            dimensions.h = 1;
            break;
        case Button:
            dimensions.x = el->x;
            dimensions.y = el->y;
            dimensions.w = strlen(el->data.button.text);
            dimensions.h = 1;
            break;
        case Container:
            // dimensions.x = 0;
            // dimensions.y = 0;
            // dimensions.w = 80;
            // dimensions.h = 30;
            break;
        case Box:
            dimensions.x = el->x;
            dimensions.y = el->y;
            dimensions.w = el->data.box.width;
            dimensions.h = el->data.box.height;
            break;
        case VAligner:
            break;
        case CodeLabel:
            break;
        }
        
    return dimensions;
}


void Renderer_Render(struct UIElement* el) {
    if (!IsElementInCurrentTree(el)) {
        printf("Element is not in current tree! %p\n",(void*)el);
        return;
    }
    SDL_Rect boundBox = GetElementDimensions(el->parent);
    

    switch(el->type) {
        case Container: {
            unsigned int i;
            if(el->data.container.children == NULL) {
                printf("Container with NULL children provided\n");
                break;
            }

            for(i = 0;i < array_size(el->data.container.children); i++) {
                Renderer_Render(el->data.container.children[i]);
            }
            break;
        }
        case Label: {
            
            BlitStr(el->data.label.text, el->fg, el->bg, el->x, el->y);
            break; 
        }
        case Button: {
            BlitStr(el->data.button.text, el->fg, el->bg, el->x, el->y);
            break; 
        }
        case Box: {
            unsigned int i = 1;
            unsigned int x,y,fg,bg,height,width;
            x = el->x;
            y = el->y;
            fg = el->fg;
            bg = el->bg;
            height = el->data.box.height;
            width = el->data.box.width;
            if(el->data.box.content != NULL) {
                Renderer_Render(el->data.box.content);
            }


            BlitChar('\xDA',fg,bg, 
                x,
                y
            );
            BlitChar('\xC0',fg,bg, 
                x,
                y+height+1
            );

            for(; i <= height; i ++) {
                BlitChar('\xB3',fg,bg, 
                    x,
                    y+i
                );
                BlitChar('\xB3',fg,bg,
                    x+width+1,
                    y+i
                );
            }

            for(i=1; i <= width; i ++) {
                BlitChar('\xC4',fg,bg,
                    x+i,
                    y
                );
                BlitChar('\xC4',fg,bg,
                    x+i,
                    y+height+1
                );
            }


            BlitChar('\xBF',fg,bg, x+i,y);
            BlitChar('\xD9',fg,bg, x+i,y+height+1);

            if(el->data.box.title != NULL && width > 2 + strlen(el->data.box.title)) {
                BlitChar('\x00',fg,bg,x+1,y);
                BlitStr(el->data.box.title,fg,bg,x+2,y);
                BlitChar('\x00',fg,bg,x+2+strlen(el->data.box.title),y);
            }

            break;
        }
        case CodeLabel: {

            unsigned char x;
            unsigned int y;
            unsigned int cursor = el->data.codelabel.buf->text.gapStart;

            // ok for future reference: 
            // whenever i talk about "line strings", i refer to those line number indicators like
            // 123 asdasdd
            // 124 agfdgfdhjf
            // 125 bjbjfhsdgd
            
            unsigned char maxLineStrLen = snprintf(NULL, 0, "%u",el->data.codelabel.startY+boundBox.h); 
            // +1 for the \0 
            char lineStr[maxLineStrLen+1]; /* turns out the lion actually does concern himself with computing the size of line strings*/ 
            
            unsigned int i,lineX = 0;
            x = 0;

            /*view auto-scroll y axis*/
            /*TODO: generalize for cases where the cursor is 2+ units out of view*/
            if(el->data.codelabel.buf->lineMap.gapStart <= el->data.codelabel.startY) {
                el->data.codelabel.startY--;  
                el->data.codelabel.startIndex -= el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY]+1;
            }
            if(el->data.codelabel.buf->lineMap.gapStart > el->data.codelabel.startY+(unsigned)boundBox.h) {
                el->data.codelabel.startIndex += el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY]+1;
                el->data.codelabel.startY++;  
            }


            /*full rerender*/
            ColorRect(el->bg, el->x, el->y, boundBox.w, boundBox.h);

            for (y = 0; y < (unsigned)boundBox.h; y++) {
                lineX = 0; // left padding
                snprintf( lineStr, maxLineStrLen+1, "%u", el->data.codelabel.startY+y+1 ); // line strings start with 1 and not 0
                for(; lineStr[lineX] != '\0';lineX++) {
                    BlitChar(lineStr[lineX],CYAN,el->bg,el->x+lineX+1,el->y+y);
                }
                
            }
            lineX += 2; // left and right padding


            /*view auto-scrolling x axis*/
            // if(el->data.codelabel.buf->column <= el->data.codelabel.startX) {
            //     el->data.codelabel.startX = el->data.codelabel.buf->column;
            // }
            if(el->data.codelabel.buf->column >= boundBox.w-lineX) {
                el->data.codelabel.startX = el->data.codelabel.buf->column-(boundBox.w-lineX)+1;
            }
            else {
                el->data.codelabel.startX = 0;
            }

            y = 0;
            i = el->data.codelabel.startIndex;
            unsigned int endY = DOUBLE_EVALUATED_min(BufferLen(&el->data.codelabel.buf->lineMap)-el->data.codelabel.startY, (unsigned)boundBox.h);

            for(; y < endY;y++) {
                unsigned char lineLen = BufferAt(&el->data.codelabel.buf->lineMap,el->data.codelabel.startY+y);
                if( lineLen < el->data.codelabel.startX) {
                    i += lineLen+1;
                    continue;
                }

                i += el->data.codelabel.startX;
                for(x=0; x < DOUBLE_EVALUATED_min((unsigned int)lineLen-el->data.codelabel.startX,(unsigned int)boundBox.w-lineX); x++) {
                    if(i==BufferLen(&el->data.codelabel.buf->text) ){
                        printf("we all die we either kill ourselves or get killed\n");
                        return;
                    }
                    BlitChar(BufferAt(&el->data.codelabel.buf->text,i), cursor != i ? el->fg : el->bg ,cursor != i? el->bg : el->fg, el->x+x+lineX,el->y+y);
                    i++;

                }
                
                if(lineX + lineLen-el->data.codelabel.startX >= (unsigned)boundBox.w) {
                    i+=lineLen-((unsigned)boundBox.w-lineX)-el->data.codelabel.startX+1;                    
                    
                }
                else {
                    BlitChar('\x19', cursor != i ? CYAN : RED, cursor != i ? el->bg : el->fg , el->x+lineLen+lineX-el->data.codelabel.startX,el->y+y);
                    i++;
                }

            }


            // if(el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY] < el->data.codelabel.startX) {
            //     y++;
            //     i+= el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY]+1;
            // }
            // i+=el->data.codelabel.startX;

            // for(; i < BufferLen(&el->data.codelabel.buf->text);i++){

            //     c = BufferAt(&el->data.codelabel.buf->text,i);
            //     printf("%u ",i);
            //     if(c == '\n') { // adding a down arrow, stolen from VZEditor
            //         BlitChar('\x19', cursor != i ? CYAN : RED, cursor != i ? el->bg : el->fg , el->x+x+lineX,el->y+y);
            //         if(el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY+y+1] < el->data.codelabel.startX) {
            //             y++;
            //             i+= el->data.codelabel.buf->lineMap.array[el->data.codelabel.startY+y]+1;
            //         }  

            //         i+= el->data.codelabel.startX;
            //         printf("(%u)\n",i);
            //         y++;
            //         x = 0;
                                        

            //     }
            //     else {
            //         BlitChar(c, cursor != i ? el->fg : el->bg ,cursor != i? el->bg : el->fg, el->x+x+lineX,el->y+y);
            //         x++;
            //     }
            // }
            // if(cursor == i) {BlitChar(' ',el->fg,el->fg,el->x+x+lineX,el->y+y);}

            break;
        }
        default:{
            printf("Thats an invalid element you're feeding me :< type:%d fg:%d bg:%d x:%d y:%d\n",el->type,el->fg, el->bg, el->x, el->y); }
    }
}

void Renderer_RenderRoot(void) {
    if(rootElement == NULL) {return;}
    Renderer_Render(rootElement);
}


void Renderer_HandleLeftClick(struct UIElement *el, bool intercepted)
{

  size_t i;
  struct MousePos pos = GetMousePos();
  if (el==NULL) {el = rootElement;};

  if(el->type == Container) {
    if(el->data.container.children == NULL) {
        printf("Warning: Container with nullptr children provided\n");
        return;
    }
  for (i = array_size(el->data.container.children); i-->0;) {
        Renderer_HandleLeftClick(el->data.container.children[i], intercepted);
  }
}

  if (!(intercepted)) {
    SDL_Rect dimensions = GetElementDimensions(el);
    if (!(pos.x >= dimensions.x && pos.x < dimensions.x+dimensions.w && pos.y >= dimensions.y && pos.y < dimensions.y+dimensions.h)) {
        return;
    }

    switch (el->type) {
      case Button:
        if(el->data.button.OnClick == NULL) {
            return;
        }
        if (el->data.button.OnClick(pos.x,pos.y)) {
          intercepted = true;
          /*Renderer_Render(el); i have no idea why i included this in the first place, but it works even better without it*/
        }
        break;
        default: break;
    }

  }
}

int Renderer_SetRootElement(struct UIElement* element) {
    rootElement = element;
    Renderer_RenderRoot();
    return 0;
}
